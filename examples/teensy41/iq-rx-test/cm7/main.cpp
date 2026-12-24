/*
 * Teensy 4.1 receiver test: the real RX pipeline (SingleIqRxT), without the rest of the
 * radio (transport, UI, persistence).
 *
 * What to use is asked at the start (key, or 1 after a few seconds):
 *   1  FunCube Pro+ on the USB host port, plugged in directly (not through a hub): 192 kHz I/Q.
 *      Audio on the shield plugged onto the Teensy (SAI1, I2C 0x0A).
 *   2  The same, with audio on a wired shield (SAI2, I2C 0x2A).
 *   3  SoftRock: its I/Q into the plugged-on shield's line input at 96 kHz, I on the left, and
 *      USB to the host port for tuning. Audio on the same shield's headphones.
 *
 * Console: LPUART6, pins 0/1, 115200. Keys:
 *   <digits> Enter   tune to a frequency in kHz
 *   , .   tune down/up 1 kHz       < >   10 kHz
 *   m     next mode                - +   volume
 *   [ ]   gain down/up: FunCube's IF, 5 dB; SoftRock: line input, 1.5 dB
 *   i     swap I and Q             h     help
 *   s     replace the dongle's signal by a synthetic one: AM (1 kHz tone), -60 dBFS, at
 *         the tuned frequency. Everything from there on is as usual.
 *   q     quiet: status lines (and the LED) off/on, to hear whether they are what you hear
 *   r     record I/Q and audio, then send them to the console (about 25 s):
 *         see capture.py, which does this and saves them.
 *
 * Every two seconds it prints:
 *   dsp      CPU time per I/Q block as a share of the block's duration, mean and worst
 *            (including interrupts). The worst can briefly exceed 100%: 10 ms are buffered.
 *   lost     FunCube: 1 ms USB packets the bus failed to deliver (a retune costs one or two)
 *   overrun  I/Q frames dropped because the DSP was late
 *   queue    audio frames waiting to be played (24 = 1 ms) when more arrive: least-most
 *   under/drop  times the audio queue ran dry / frames dropped because it was full
 *   fifo     times the SAI ran out of samples in mid-stream: a click each
 *   S        signal in the IF filter, dBFS, and the AGC's gain
 *   peak     strongest signal in the receiver's passband, dBFS, and its frequency
 *
 * The LED toggles while running. If something goes wrong the console says what and where:
 *   TRAP / FAULT  a failed assertion, stack overflow, fault etc.; the LED then flickers fast
 *   STUCK         the console task hasn't run for a while; prints where each task is.
 *   BLOCKED       as STUCK, but not even the watchdog task can run: an interrupt that never
 *                 stops, or a loop with FreeRTOS's interrupts masked.
 *                 Look the addresses up with arm-none-eabi-addr2line -Cfe <elf>.
 */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"
#include "pin_mux.h"

#include <tinyusb/host/usb_host.h>
#include <tinyusb/host/usbh.h>

#include <audio/SaiAudioOutput.h>
#include <iq/source/ShieldIqSource.h>
#include <iq/source/UsbAudioIqSource.h>
#include <radios/iq/SingleIqRxT.h>
#include <settings/control/usb/FunCubeDongleT.h>
#include <settings/control/usb/SoftRockT.h>
#include <settings/model/meta/mode/basicModes.h>
#include <settings/model/radio/iq/SingleIqRxSettings.h>

namespace {

constexpr uint32_t FUNCUBE_RATE_HZ = 192000;
constexpr uint32_t SOFTROCK_RATE_HZ = 96000;
constexpr uint32_t REPORT_MS = 2000;

/** What differs between the two sources of I/Q. */
struct Rig
{
  const char* pName;
  uint32_t rateHz;
  // Keep the wanted signal off the centre, where there is a DC spike (and the SoftRock's hum
  // and noise), and inside the flat part of the passband. Retuning the hardware interrupts the
  // signal, so only do it when a frequency can't be reached otherwise.
  int64_t centreOffsetHz;
  int64_t minOffsetHz;
  int64_t maxOffsetHz;
  int64_t minFrequencyHz;
  int64_t maxFrequencyHz;
  int64_t firstFrequencyHz;
  uint32_t firstMode; // index into MODES
};
constexpr Rig FUNCUBE = { "FunCube", FUNCUBE_RATE_HZ, 24000, 10000, 80000, 150000, 1900000000, 1000000, 0 };
constexpr Rig SOFTROCK = { "SoftRock", SOFTROCK_RATE_HZ, 12000, 5000, 40000, 1800000, 30000000, 7100000, 1 };
const Rig* g_pRig = &FUNCUBE;

constexpr makesdr_ModeType MODES[] = {
  makesdr_ModeType_MODE_AMN, makesdr_ModeType_MODE_LSB, makesdr_ModeType_MODE_USB,
  makesdr_ModeType_MODE_CWU, makesdr_ModeType_MODE_FMN
};
constexpr uint32_t MODE_COUNT = sizeof(MODES) / sizeof(MODES[0]);

/** Stands in for the transport: keeps the latest figures instead of sending them to a UI. */
class Meters : public IRadioPublishers
{
public:
  IqPublisher* getIqPublisher() override { return nullptr; }
  RxMeteringPublisher* getRxMeteringPublisher() override { return &m_metering; }
  SpectrumPublisher* getSpectrumPublisher() override { return &m_spectrum; }

  [[nodiscard]] float signalDb() const { return m_metering.m_message.rssiDbFs(); }
  [[nodiscard]] float agcGainDb() const { return m_metering.m_message.agcGainDb(); }
  [[nodiscard]] float peakDb() const { return m_spectrum.m_peakDb; }
  [[nodiscard]] int32_t peakOffsetHz() const { return m_spectrum.m_peakOffsetHz; }

private:
  struct Metering : RxMeteringPublisher
  {
    RxMeteringMessage* reserve() override { return &m_message; }
    void commit(RxMeteringMessage*) override {}
    RxMeteringMessage m_message;
  };

  struct Spectrum : SpectrumPublisher
  {
    SpectrumMessage* reserve() override { return &m_message; }
    void commit(SpectrumMessage*) override
    {
      constexpr int32_t HALF = MONITOR_FFT_SIZE / 2;
      constexpr int32_t DC_BINS = 5; // about 1 kHz either side
      const uint8_t* pBins = m_message.bins().bytes;
      int32_t best = 0;
      for (int32_t i = 0; i < 2 * HALF; ++i) {
        if (std::abs(i - HALF) > DC_BINS && pBins[i] > pBins[best]) {
          best = i;
        }
      }
      m_peakDb = m_message.floor() + pBins[best] * (m_message.ceiling() - m_message.floor()) / 255.0f;
      m_peakOffsetHz = (best - HALF) * static_cast<int32_t>(g_pRig->rateHz) / (2 * HALF);
    }
    SpectrumMessage m_message;
    volatile float m_peakDb = -200.0f;
    volatile int32_t m_peakOffsetHz = 0;
  };

  Metering m_metering;
  Spectrum m_spectrum;
};

/** A stretch of I/Q as received and audio as demodulated, started together. */
struct Recording
{
  static constexpr uint32_t IQ_FRAMES = 32768;    // 171 ms at 192 kHz
  static constexpr uint32_t AUDIO_FRAMES = 48000; // 2 s
  int16_t iq[2 * IQ_FRAMES];
  int16_t audio[AUDIO_FRAMES];
  volatile uint32_t iqCount;
  volatile uint32_t audioCount;
  volatile bool on;
};
BOARD_OCRAM_BSS Recording g_recording;

volatile bool g_synthetic = false;
volatile bool g_swapIq = false;
bool g_quiet = false;
volatile int32_t g_syntheticOffsetHz = 0;

/** SingleIqRxT, timing each block, with taps on its input and output. */
class TimedReceiver : public SingleIqRxT<SingleIqRxSettings>
{
public:
  using SingleIqRxT::SingleIqRxT;

  ResultCode configure(const Config::IqReceiver::Fields& config) override
  {
    const ResultCode rc = m_iqIo.configure(config.iqIo);
    if (rc != ResultCode::OK) return rc;
    m_rxPipelineA.initialise(&m_iqIo, &m_audioTap);
    m_iqIo.setIqSink(this);
    return ResultCode::OK;
  }

  struct QueueRange
  {
    uint32_t least;
    uint32_t most;
  };

  QueueRange takeQueueRange()
  {
    taskENTER_CRITICAL();
    const QueueRange range = m_audioTap.m_queue;
    m_audioTap.m_queue = { UINT32_MAX, 0 };
    taskEXIT_CRITICAL();
    return range;
  }

  uint32_t sinkIq(ComplexSamplesBuffer& samples, uint32_t length) override
  {
    if (g_swapIq) {
      for (uint32_t i = 0; i < length; ++i) {
        samples[i] = { samples[i].imag(), samples[i].real() };
      }
    }
    if (g_synthetic) {
      synthesise(samples, length);
    }
    if (g_recording.on) {
      for (uint32_t i = 0; i < length && g_recording.iqCount < Recording::IQ_FRAMES; ++i) {
        const uint32_t n = g_recording.iqCount;
        g_recording.iq[2 * n] = static_cast<int16_t>(samples[i].real() * 32768.0f);
        g_recording.iq[2 * n + 1] = static_cast<int16_t>(samples[i].imag() * 32768.0f);
        g_recording.iqCount = n + 1U;
      }
    }
    const uint32_t start = DWT->CYCCNT;
    const uint32_t result = SingleIqRxT::sinkIq(samples, length);
    const uint32_t cycles = DWT->CYCCNT - start;
    taskENTER_CRITICAL();
    m_cycles += cycles;
    m_samples += length;
    m_worstPercent = std::max(m_worstPercent, percent(cycles, length));
    taskEXIT_CRITICAL();
    return result;
  }

  struct Load
  {
    uint32_t mean;  // %
    uint32_t worst;
  };

  Load takeLoad()
  {
    taskENTER_CRITICAL();
    const Load load{ percent(m_cycles, m_samples), m_worstPercent };
    m_cycles = 0;
    m_samples = 0;
    m_worstPercent = 0;
    taskEXIT_CRITICAL();
    return load;
  }

private:
  /** Between the demodulator and the mixer. */
  struct AudioTap : AudioSink
  {
    explicit AudioTap(AudioSink& next) : m_next(next) {}
    uint32_t sinkAudio(const RealSamplesRef& samples, uint32_t length, uint32_t channels) override
    {
      if (const SaiAudioOutput* pOutput = SaiAudioOutput::active()) {
        const uint32_t queued = pOutput->queuedFrames();
        taskENTER_CRITICAL();
        m_queue = { std::min(m_queue.least, queued), std::max(m_queue.most, queued) };
        taskEXIT_CRITICAL();
      }
      if (g_recording.on) {
        for (uint32_t i = 0; i < length && g_recording.audioCount < Recording::AUDIO_FRAMES; i += channels) {
          g_recording.audio[g_recording.audioCount] =
            static_cast<int16_t>(std::clamp(samples[i], -1.0f, 1.0f) * 32767.0f);
          g_recording.audioCount = g_recording.audioCount + 1U;
        }
      }
      return m_next.sinkAudio(samples, length, channels);
    }
    AudioSink& m_next;
    QueueRange m_queue{ UINT32_MAX, 0 };
  };

  void synthesise(ComplexSamplesBuffer& samples, uint32_t length)
  {
    constexpr float TWO_PI = 6.2831853f;
    const float carrierStep = TWO_PI * static_cast<float>(g_syntheticOffsetHz) / g_pRig->rateHz;
    for (uint32_t i = 0; i < length; ++i) {
      const float level = 0.001f * (1.0f + 0.5f * std::sin(m_tonePhase));
      samples[i] = { level * std::cos(m_carrierPhase), level * std::sin(m_carrierPhase) };
      m_tonePhase += TWO_PI * 1000.0f / g_pRig->rateHz;
      m_carrierPhase += carrierStep;
      m_tonePhase -= (m_tonePhase > TWO_PI) ? TWO_PI : 0.0f;
      m_carrierPhase -= (m_carrierPhase > TWO_PI) ? TWO_PI : 0.0f;
      m_carrierPhase += (m_carrierPhase < -TWO_PI) ? TWO_PI : 0.0f;
    }
  }

  AudioTap m_audioTap{ m_mixer.inputA() };
  float m_tonePhase = 0.0f;
  float m_carrierPhase = 0.0f;

  static uint32_t percent(uint64_t cycles, uint32_t samples)
  {
    return (samples == 0) ? 0 : static_cast<uint32_t>(cycles * 100U * g_pRig->rateHz / samples / SystemCoreClock);
  }

  uint64_t m_cycles = 0;
  uint32_t m_samples = 0;
  uint32_t m_worstPercent = 0;
};

BOARD_OCRAM_BSS ComplexPingPongBuffers g_buffers;
BOARD_OCRAM_BSS Meters g_meters;
BOARD_OCRAM_BSS BandCategoryList g_bands; // none: tuning here isn't by band
ModeList g_modes(basicModes);

/**
 * Not a global: it copies global window functions, which might not have been initialised
 * before it. First called from the console task.
 */
TimedReceiver&
receiver()
{
  BOARD_OCRAM_BSS static TimedReceiver s_receiver(g_buffers, g_bands, g_modes, &g_meters);
  return s_receiver;
}

FunCubeDongleT<SingleIqRxSettings> g_funCube;
SoftRockT<SingleIqRxSettings> g_softRock;
SingleIqRxSettings g_settings;

int64_t g_centreHz = 0;
int64_t g_vfoHz = 0;
uint32_t g_modeIndex = 0;
uint8_t g_lineInLevel = 0;
float g_ifGainDb = 20.0f;
float g_volume = 0.6f;
bool g_receiverStarted = false;
volatile TickType_t g_consoleAlive = 0;   // when the console task last came round
volatile TickType_t g_watchdogAlive = 0;  // likewise the watchdog task

// ---- Settings ----

/** Applies whatever is marked as present in the settings, as SingleIqRxRadio does. */
void
applySettings()
{
  auto& body = g_settings.body();
  body.has_active_bands = true;
  body.active_bands.has_focus_band = true;

  ResultCode rc = receiver().apply(g_settings);
  if (rc != ResultCode::OK) {
    PRINTF("receiver settings failed (code %d)\r\n", static_cast<int>(rc));
  }
  rc = (g_pRig == &SOFTROCK) ? g_softRock.applySettings(g_settings) : g_funCube.applySettings(g_settings);
  if (rc != ResultCode::OK) {
    PRINTF("%s settings failed (code %d)\r\n", g_pRig->pName, static_cast<int>(rc));
  }
  g_settings.setAllFieldsPresence(false);
}

makesdr_SingleIqBandSettingsPb&
band()
{
  return g_settings.body().active_bands.focus_band;
}

void
setFrequency(bool forceCentre)
{
  g_syntheticOffsetHz = static_cast<int32_t>(g_vfoHz - g_centreHz); // updated below if that changes
  const int64_t offset = std::llabs(g_vfoHz - g_centreHz);
  if (forceCentre || offset < g_pRig->minOffsetHz || offset > g_pRig->maxOffsetHz) {
    g_centreHz = g_vfoHz - g_pRig->centreOffsetHz;
    g_syntheticOffsetHz = static_cast<int32_t>(g_pRig->centreOffsetHz);
    band().has_rf = true;
    band().rf.has_frequency = true;
    band().rf.frequency.value = g_centreHz;
  }
  band().has_focus_pipeline = true;
  band().focus_pipeline.has_base = true;
  band().focus_pipeline.base.has_rf = true;
  band().focus_pipeline.base.rf.has_frequency = true;
  band().focus_pipeline.base.rf.frequency.value = g_vfoHz;
}

void
setMode()
{
  band().has_focus_pipeline = true;
  band().focus_pipeline.has_base = true;
  PipelineSettings& pipeline = g_settings.activeBands()->focusBandSettings()->focusPipeline()->base();
  pipeline.setModeRequest(static_cast<Mode::Type>(MODES[g_modeIndex]));
  (void)pipeline.autoCompleteMode(&g_modes);
}

void
setIfGain()
{
  band().has_if_ = true;
  band().if_.has_gain = true;
  band().if_.gain.value = g_ifGainDb;
}

void
setVolume()
{
  auto& body = g_settings.body();
  body.has_receiver = true;
  body.receiver.has_af = true;
  body.receiver.af.has_volume = true;
  body.receiver.af.volume.value = g_volume;
}

void
applyAll()
{
  g_settings.body().active_bands.has_focus_band = true; // or there are no band settings to set
  setFrequency(true);
  setMode();
  setIfGain();
  setVolume();
  band().rf.has_gain = true; // LNA on
  band().rf.gain.value = 0.0f;
  band().if_.has_bandwidth = true;
  band().if_.bandwidth = 200000;
  band().focus_pipeline.has_agc_speed = true;
  band().focus_pipeline.agc_speed = makesdr_AgcSpeed_AGC_MEDIUM;
  applySettings();
}

// ---- Console ----

void
printTuning()
{
  const int32_t gainTenths = (g_pRig == &SOFTROCK) ? 15 * g_lineInLevel : 10 * static_cast<int32_t>(g_ifGainDb);
  PRINTF("%u.%03u kHz %s, %s at %u.%03u kHz, gain %d.%d dB%s, volume %d%%\r\n",
         (unsigned)(g_vfoHz / 1000), (unsigned)(g_vfoHz % 1000), g_modes.findModeByType(MODES[g_modeIndex])->label,
         g_pRig->pName, (unsigned)(g_centreHz / 1000), (unsigned)(g_centreHz % 1000), (int)(gainTenths / 10),
         (int)(gainTenths % 10), g_swapIq ? ", I/Q swapped" : "",
         (int)std::lround(g_volume * 100.0f));
}

void
printHelp()
{
  PRINTF("keys: <kHz> Enter = tune, , . = -/+ 1 kHz, < > = -/+ 10 kHz, m = mode, - + = volume, [ ] = gain,\r\n"
         "      i = swap I/Q, s = synthetic signal on/off, q = status lines on/off, r = record and send (use capture.py)\r\n");
}

void
tuneTo(int64_t hz)
{
  if (hz < g_pRig->minFrequencyHz || hz > g_pRig->maxFrequencyHz) {
    PRINTF("out of range\r\n");
    return;
  }
  g_vfoHz = hz;
  setFrequency(false);
  applySettings();
  printTuning();
}

/** One named block of 16-bit samples in base64, for capture.py. */
void
sendSamples(const char* pName, uint32_t rateHz, const int16_t* pSamples, uint32_t count)
{
  static const char DIGITS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  constexpr uint32_t LINE_BYTES = 72;
  const auto* pBytes = reinterpret_cast<const uint8_t*>(pSamples);
  const uint32_t size = count * sizeof(int16_t);
  char line[LINE_BYTES / 3 * 4 + 1];
  PRINTF("BEGIN %s %u %u\r\n", pName, (unsigned)size, (unsigned)rateHz);
  for (uint32_t start = 0; start < size; start += LINE_BYTES) {
    uint32_t n = 0;
    for (uint32_t i = start; i < start + LINE_BYTES && i < size; i += 3) {
      const uint32_t group = (pBytes[i] << 16) | ((i + 1 < size ? pBytes[i + 1] : 0) << 8) | (i + 2 < size ? pBytes[i + 2] : 0);
      for (int32_t shift = 18; shift >= 0; shift -= 6) {
        line[n++] = DIGITS[(group >> shift) & 63U];
      }
    }
    line[n] = 0;
    PRINTF("%s\r\n", line);
    g_consoleAlive = xTaskGetTickCount(); // this takes a while
  }
  PRINTF("END %s\r\n", pName);
}

void
recordAndSend()
{
  g_recording.iqCount = 0;
  g_recording.audioCount = 0;
  g_recording.on = true;
  for (uint32_t i = 0; i < 40 && g_recording.audioCount < Recording::AUDIO_FRAMES; ++i) {
    vTaskDelay(pdMS_TO_TICKS(100));
    g_consoleAlive = xTaskGetTickCount();
  }
  g_recording.on = false;
  sendSamples("iq", g_pRig->rateHz, g_recording.iq, 2 * g_recording.iqCount);
  sendSamples("audio", SaiAudioOutput::SAMPLE_RATE_HZ, g_recording.audio, g_recording.audioCount);
}

void
handleKey(char key)
{
  static uint32_t s_entry = 0;
  static bool s_entering = false;
  if (key >= '0' && key <= '9') {
    s_entry = std::min<uint32_t>(s_entry, 9999999U) * 10U + static_cast<uint32_t>(key - '0');
    s_entering = true;
    PUTCHAR(key);
    return;
  }
  if (s_entering) {
    const uint32_t kHz = s_entry;
    s_entering = false;
    s_entry = 0;
    PRINTF("\r\n");
    if (key == '\r' || key == '\n') {
      tuneTo(static_cast<int64_t>(kHz) * 1000);
      return;
    }
  }
  switch (key) {
    case ',':
      tuneTo(g_vfoHz - 1000);
      return;
    case '.':
      tuneTo(g_vfoHz + 1000);
      return;
    case '<':
      tuneTo(g_vfoHz - 10000);
      return;
    case '>':
      tuneTo(g_vfoHz + 10000);
      return;
    case 'm':
      g_modeIndex = (g_modeIndex + 1) % MODE_COUNT;
      g_settings.body().active_bands.has_focus_band = true;
      setMode();
      break;
    case '+':
    case '-':
      g_volume = std::clamp(g_volume + ((key == '+') ? 0.05f : -0.05f), 0.0f, 1.0f);
      setVolume();
      break;
    case 'i':
      g_swapIq = !g_swapIq;
      printTuning();
      return;
    case '[':
    case ']':
      if (g_pRig == &SOFTROCK) {
        if (key == ']' && g_lineInLevel < 15) {
          ++g_lineInLevel;
        }
        else if (key == '[' && g_lineInLevel > 0) {
          --g_lineInLevel;
        }
        (void)teensy41::audio::AudioShield::onSai(1).setLineInLevel(g_lineInLevel);
        printTuning();
        return;
      }
      g_ifGainDb = std::clamp(g_ifGainDb + ((key == ']') ? 5.0f : -5.0f), 0.0f, 55.0f);
      setIfGain();
      break;
    case 's':
      g_synthetic = !g_synthetic;
      PRINTF("%s signal\r\n", g_synthetic ? "synthetic" : "real");
      return;
    case 'q':
      g_quiet = !g_quiet;
      PRINTF("status lines %s\r\n", g_quiet ? "off" : "on");
      return;
    case 'r':
      recordAndSend();
      return;
    case 'h':
      printHelp();
      return;
    default:
      return;
  }
  applySettings();
  printTuning();
}

void
report()
{
  const UsbAudioIqSource* pUsb = UsbAudioIqSource::active();
  const ShieldIqSource* pShield = ShieldIqSource::active();
  const SaiAudioOutput* pOutput = SaiAudioOutput::active();
  if ((pUsb == nullptr && pShield == nullptr) || pOutput == nullptr) {
    return;
  }
  const TimedReceiver::Load load = receiver().takeLoad();
  if (pUsb != nullptr && !pUsb->isStreaming()) {
    PRINTF("no I/Q stream: is the FunCube plugged in?\r\n");
    return;
  }
  const TimedReceiver::QueueRange queue = receiver().takeQueueRange();
  const int64_t peakHz = g_centreHz + g_meters.peakOffsetHz();
  PRINTF("dsp %u%% worst %u%% | lost %u overrun %u | queue %u-%u under %u drop %u fifo %u | S %d AGC %d dB | peak %d dB at %u kHz\r\n",
         (unsigned)load.mean, (unsigned)load.worst, (unsigned)(pUsb != nullptr ? pUsb->lostPackets() : 0),
         (unsigned)(pUsb != nullptr ? pUsb->overrunFrames() : pShield->overrunFrames()), (unsigned)(queue.most == 0 ? 0 : queue.least), (unsigned)queue.most, (unsigned)pOutput->underruns(),
         (unsigned)pOutput->droppedFrames(), (unsigned)pOutput->fifoErrors(), (int)std::lround(g_meters.signalDb()),
         (int)std::lround(g_meters.agcGainDb()), (int)std::lround(g_meters.peakDb()), (unsigned)(peakHz / 1000));
}

void
printMemory()
{
  const TaskHandle_t iqTask = xTaskGetHandle(g_pRig == &SOFTROCK ? "SHIELDIQ" : "USBIQ");
  const TaskHandle_t usbTask = xTaskGetHandle("USB Host");
  PRINTF("unused stack (words): console %u, I/Q %u, USB %u; free heap %u bytes\r\n",
         (unsigned)uxTaskGetStackHighWaterMark(nullptr),
         iqTask != nullptr ? (unsigned)uxTaskGetStackHighWaterMark(iqTask) : 0U,
         usbTask != nullptr ? (unsigned)uxTaskGetStackHighWaterMark(usbTask) : 0U, (unsigned)xPortGetFreeHeapSize());
}

/** 1, 2 or 3: see the top. */
char
chooseSetup()
{
  char choice = '1';
  PRINTF("press 1 for FunCube, 2 for FunCube + wired shield, 3 for SoftRock\r\n");
  for (uint32_t i = 0; i < 50; ++i) {
    vTaskDelay(pdMS_TO_TICKS(100));
    g_consoleAlive = xTaskGetTickCount();
    if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) != 0U) {
      const char key = static_cast<char>(LPUART_ReadByte(LPUART6));
      if (key >= '1' && key <= '3') {
        choice = key;
        break;
      }
    }
  }
  return choice;
}

bool
startReceiver()
{
  const char setup = chooseSetup();
  g_pRig = (setup == '3') ? &SOFTROCK : &FUNCUBE;
  g_vfoHz = g_pRig->firstFrequencyHz;
  g_modeIndex = g_pRig->firstMode;
  PRINTF("%s: I/Q at %u Hz, audio on SAI%u\r\n", g_pRig->pName, (unsigned)g_pRig->rateHz, setup == '2' ? 2U : 1U);

  Config::IqReceiver::Fields config;
  if (g_pRig == &SOFTROCK) {
    Config::AdcIqSource::Fields source;
    source.sampleRate = g_pRig->rateHz;
    config.iqIo.iqSource = source;
  }
  else {
    Config::AudioSignalIqSource::Fields source;
    source.audioInput.sampleRate = g_pRig->rateHz;
    config.iqIo.iqSource = source;
  }
  Config::SaiAudio::Fields audio;
  audio.sai = (setup == '2') ? 2 : 1;
  config.iqIo.audioOutput = audio;

  PRINTF("creating receiver\r\n");
  (void)receiver();
  PRINTF("configuring receiver\r\n");
  const TickType_t start = xTaskGetTickCount();
  ResultCode rc = receiver().configure(config);
  if (rc != ResultCode::OK) {
    PRINTF("receiver configure failed (code %d)\r\n", static_cast<int>(rc));
    return false;
  }
  PRINTF("configured in %u ms\r\n", (unsigned)pdTICKS_TO_MS(xTaskGetTickCount() - start));
  NVIC_EnableIRQ(USB_OTG2_IRQn); // in case reportBlocked() had to turn it off
  PRINTF("starting receiver\r\n");
  rc = receiver().start();
  if (rc != ResultCode::OK) {
    PRINTF("receiver start failed (code %d): is that audio shield connected?\r\n", static_cast<int>(rc));
    return false;
  }
  return true;
}

void
consoleTask(void*)
{
  g_receiverStarted = startReceiver();
  PRINTF("receiver %s\r\n", g_receiverStarted ? "started" : "NOT started");
  // It needn't be plugged in yet
  (void)((g_pRig == &SOFTROCK) ? g_softRock.open() : g_funCube.open());

  bool mounted = false;
  TickType_t lastReport = xTaskGetTickCount();
  TickType_t mountedAt = 0;
  uint32_t reports = 0;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(10));
    g_consoleAlive = xTaskGetTickCount();
    // The device forgets its settings when unplugged, so send them each time it appears.
    // Its HID interface may be ready slightly after the device itself.
    const bool present = tuh_mounted(1);
    if (!present) {
      mounted = false;
      mountedAt = xTaskGetTickCount();
    }
    else if (!mounted && xTaskGetTickCount() - mountedAt >= pdMS_TO_TICKS(500)) {
      mounted = true;
      applyAll();
      printTuning();
    }
    if (!g_quiet && xTaskGetTickCount() - lastReport >= pdMS_TO_TICKS(REPORT_MS)) {
      lastReport = xTaskGetTickCount();
      BOARD_LedToggle();
      if (g_receiverStarted) {
        report();
      }
      if (++reports % 15 == 5) {
        printMemory();
      }
    }
    if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) != 0U) {
      handleKey(static_cast<char>(LPUART_ReadByte(LPUART6)));
    }
  }
}

// ---- Finding out where it's stuck (no debugger on Teensy) ----

/** Prints what look like return addresses in a stack, innermost first. */
void
printCallers(const uint32_t* pStack)
{
  extern const uint32_t textEnd __asm__("__etext");
  constexpr uint32_t TEXT_START = 0x60002400U;
  constexpr uint32_t DTCM_END = 0x20020000U;
  const auto end = reinterpret_cast<uint32_t>(&textEnd);
  for (uint32_t i = 0, found = 0; i < 400 && found < 16 && reinterpret_cast<uint32_t>(pStack + i) < DTCM_END; ++i) {
    if ((pStack[i] & 1U) != 0 && pStack[i] > TEXT_START && pStack[i] < end) {
      PRINTF(" %x", (unsigned)(pStack[i] - 1U));
      ++found;
    }
  }
  PRINTF("\r\n");
}

/** Where a task that isn't running left off, from the registers FreeRTOS saved on its stack. */
void
printTask(const char* pName)
{
  const TaskHandle_t task = xTaskGetHandle(pName);
  if (task == nullptr) {
    return;
  }
  const uint32_t* pSaved = *reinterpret_cast<const uint32_t* const*>(task); // the TCB starts with its stack pointer
  const bool hasFp = (pSaved[8] & 0x10U) == 0;                              // r4-r11, then EXC_RETURN
  const uint32_t* pFrame = pSaved + 9 + (hasFp ? 16 : 0);                   // r0-r3, r12, lr, pc, xpsr
  PRINTF("  %s: state %u, pc %x lr %x, callers", pName, (unsigned)eTaskGetState(task), (unsigned)pFrame[6],
         (unsigned)pFrame[5]);
  printCallers(pFrame + 8);
}

/** Outranks everything else, to report when the console task gets nowhere. */
void
watchdogTask(void*)
{
  for (uint32_t seconds = 1;; ++seconds) {
    vTaskDelay(pdMS_TO_TICKS(1000));
    g_watchdogAlive = xTaskGetTickCount();
    if (seconds % 3 == 0 && xTaskGetTickCount() - g_consoleAlive >= pdMS_TO_TICKS(3000)) {
      PRINTF("STUCK\r\n");
      printTask("console");
      printTask("USBIQ");
      printTask("SHIELDIQ");
      printTask("USB Host");
    }
  }
}

/** A timer interrupt every second that nothing but a fault or cpsid can hold off. */
void
startBlockedMonitor()
{
  CLOCK_EnableClock(kCLOCK_Pit);
  PIT->MCR = 0;
  PIT->CHANNEL[0].TCTRL = 0; // the boot ROM leaves it running, and LDVAL only loads on a restart
  PIT->CHANNEL[0].LDVAL = CLOCK_GetFreq(kCLOCK_PerClk) - 1U;
  PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
  PIT->CHANNEL[0].TCTRL = PIT_TCTRL_TIE_MASK | PIT_TCTRL_TEN_MASK;
  NVIC_SetPriority(PIT_IRQn, 0); // so it mustn't call FreeRTOS
  NVIC_EnableIRQ(PIT_IRQn);
}

} // namespace

int
main()
{
  BOARD_InitHardware();
  BOARD_InitCodecI2cPins();
  BOARD_InitSai1Pins();
  BOARD_InitSai2Pins();
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  PRINTF("\r\nteensy41 receiver test\r\n");
  PRINTF("build %s %s\r\n", __DATE__, __TIME__);
  PRINTF("USB host init: %s\r\n", USB_Host_Init() ? "ok" : "FAILED");
  printHelp();

  xTaskCreate(consoleTask, "console", 4096, nullptr, 1, nullptr);
  startBlockedMonitor();
  xTaskCreate(watchdogTask, "watchdog", 512, nullptr, 8, nullptr);
  vTaskStartScheduler();
  for (;;) {
  }
}

// ---- Traps ----

namespace {
[[noreturn]] void
flicker()
{
  __disable_irq();
  for (;;) {
    BOARD_LedToggle();
    for (uint32_t i = 0; i < 2000000U; ++i) {
      __NOP(); // not optimised away
    }
  }
}
} // namespace

extern "C" {

/** configASSERT */
void
vAssertCalled(const char* pFile, int line)
{
  __disable_irq();
  PRINTF("\r\nTRAP: FreeRTOS assertion, %s:%d, callers", pFile, line);
  printCallers(static_cast<const uint32_t*>(__builtin_frame_address(0)));
  flicker();
}

/** assert(), e.g. in the NXP drivers. newlib's would hang silently. */
void
__assert_func(const char* pFile, int line, const char*, const char* pExpression)
{
  __disable_irq();
  PRINTF("\r\nTRAP: assert(%s), %s:%d, callers", pExpression, pFile, line);
  printCallers(static_cast<const uint32_t*>(__builtin_frame_address(0)));
  flicker();
}

/** Where abort() ends up. */
void
_exit(int code)
{
  __disable_irq();
  PRINTF("\r\nTRAP: exit(%d), callers", code);
  printCallers(static_cast<const uint32_t*>(__builtin_frame_address(0)));
  flicker();
}

void
vApplicationMallocFailedHook(void)
{
  __disable_irq();
  PRINTF("\r\nTRAP: FreeRTOS heap exhausted, %u bytes free, callers", (unsigned)xPortGetFreeHeapSize());
  printCallers(static_cast<const uint32_t*>(__builtin_frame_address(0)));
  flicker();
}

void
vApplicationStackOverflowHook(TaskHandle_t, char* pName)
{
  __disable_irq();
  PRINTF("\r\nTRAP: stack overflow in task %s\r\n", pName);
  flicker();
}

__attribute__((used)) void
reportFault(const uint32_t* pFrame)
{
  PRINTF("\r\nFAULT: pc %x lr %x CFSR %x HFSR %x BFAR %x MMFAR %x, callers", (unsigned)pFrame[6], (unsigned)pFrame[5],
         (unsigned)SCB->CFSR, (unsigned)SCB->HFSR, (unsigned)SCB->BFAR, (unsigned)SCB->MMFAR);
  printCallers(pFrame + 8);
  flicker();
}

/** pFrame: what the timer interrupted. */
__attribute__((used)) void
reportBlocked(const uint32_t* pFrame)
{
  static TickType_t s_lastAlive = 0;
  static uint32_t s_blockedSeconds = 0;
  PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;

  s_blockedSeconds = (g_watchdogAlive == s_lastAlive) ? s_blockedSeconds + 1U : 0U;
  s_lastAlive = g_watchdogAlive;
  if (s_blockedSeconds >= 3U) {
    const uint32_t exception = pFrame[7] & 0x1FFU; // 0 = a task, 16 + n = IRQ n
    PRINTF("\r\nBLOCKED: in exception %u, pc %x lr %x, basepri %x, USBSTS %x USBINTR %x PORTSC %x USBCMD %x, callers",
           (unsigned)exception, (unsigned)pFrame[6], (unsigned)pFrame[5], (unsigned)__get_BASEPRI(),
           (unsigned)USB2->USBSTS, (unsigned)USB2->USBINTR, (unsigned)USB2->PORTSC1, (unsigned)USB2->USBCMD);
    printCallers(pFrame + 8);
    PRINTF("  interrupts active %x %x %x %x %x, pending %x %x %x %x %x\r\n", (unsigned)NVIC->IABR[0],
           (unsigned)NVIC->IABR[1], (unsigned)NVIC->IABR[2], (unsigned)NVIC->IABR[3], (unsigned)NVIC->IABR[4],
           (unsigned)(NVIC->ISPR[0] & NVIC->ISER[0]), (unsigned)(NVIC->ISPR[1] & NVIC->ISER[1]),
           (unsigned)(NVIC->ISPR[2] & NVIC->ISER[2]), (unsigned)(NVIC->ISPR[3] & NVIC->ISER[3]),
           (unsigned)(NVIC->ISPR[4] & NVIC->ISER[4]));
    if (exception == 16U + USB_OTG2_IRQn) {
      NVIC_DisableIRQ(USB_OTG2_IRQn); // see what happens without it
      PRINTF("  USB interrupt turned off\r\n");
    }
    s_blockedSeconds = 0;
  }
  __DSB(); // or the cleared flag might not be seen before returning
}

__attribute__((naked)) void
PIT_IRQHandler(void)
{
  __asm volatile("tst lr, #4 \n ite eq \n mrseq r0, msp \n mrsne r0, psp \n b reportBlocked");
}

__attribute__((naked)) void
HardFault_Handler(void)
{
  // The stack in use when it happened: the task's or the interrupts'
  __asm volatile("tst lr, #4 \n ite eq \n mrseq r0, msp \n mrsne r0, psp \n b reportFault");
}

} // extern "C"
