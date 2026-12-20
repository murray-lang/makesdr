/*
 * Teensy 4.1 audio hardware test: two PJRC audio shields (SGTL5000).
 *
 *   Shield 1, plugged on, SAI1 @ 96 kHz, I2C 0x0A: line-in = IQ from the QSD.
 *   Shield 2, wired to SAI2 @ 24 kHz, I2C 0x2A: speaker/mic (optional).
 *
 * Console (LPUART6, pins 0/1, 115200) prints once a second:
 *   - measured frame rate of each SAI (should read 96000 and 24000),
 *   - I and Q (and mic) peak and RMS level in dBFS,
 *   - FIFO error counts (should stay 0).
 * Keys:
 *   p   shield 1: IQ passthrough to its headphones on/off (I left, Q right)
 *   m   shield 2: 1 kHz tone <-> mic loopback to its headphones
 *   + - shield 1 line-in gain up/down (1.5 dB steps)
 *   h   help
 *
 * The LED toggles once a second while running; solid = FreeRTOS trap,
 * fast flicker = HardFault (as in the bring-up example).
 */
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"
#include "pin_mux.h"

#include "teensy41/audio/SaiDuplex.h"
#include "teensy41/audio/Sgtl5000.h"

using teensy41::audio::SaiDuplex;
using teensy41::audio::Sgtl5000;

namespace {

constexpr uint32_t IQ_RATE = 96000;
constexpr uint32_t IQ_MCLK = 256 * 96000;   // 24.576 MHz
constexpr uint32_t IQ_HALF_FRAMES = 256;    // 2.67 ms per half

constexpr uint32_t AF_RATE = 24000;
constexpr uint32_t AF_MCLK = 256 * 48000;   // 12.288 MHz: SGTL5000 runs SYS_FS 48k, divided by 2
constexpr uint32_t AF_HALF_FRAMES = 64;     // 2.67 ms per half

constexpr uint8_t DMA_IRQ_PRIORITY = 3;     // below configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (2)

constexpr uint32_t TONE_PERIOD = AF_RATE / 1000; // 1 kHz at 24 kHz: 24 samples per cycle

} // namespace

// DMA buffers: non-cacheable (DTCM). 2 halves x frames x 2 channels.
AT_NONCACHEABLE_SECTION_ALIGN(int32_t g_iqRx[2 * IQ_HALF_FRAMES * 2], 32);
AT_NONCACHEABLE_SECTION_ALIGN(int32_t g_iqTx[2 * IQ_HALF_FRAMES * 2], 32);
AT_NONCACHEABLE_SECTION_ALIGN(int32_t g_afRx[2 * AF_HALF_FRAMES * 2], 32);
AT_NONCACHEABLE_SECTION_ALIGN(int32_t g_afTx[2 * AF_HALF_FRAMES * 2], 32);

namespace {

/** Peak and mean-square of a stereo stream, accumulated in the DMA ISR. */
struct StereoMeter
{
  int32_t peak[2] = { 0, 0 };
  double sumSquares[2] = { 0.0, 0.0 };
  uint32_t frames = 0;

  void add(const int32_t* pFrames, uint32_t frameCount)
  {
    constexpr double scale = 1.0 / 2147483648.0;
    for (uint32_t i = 0; i < frameCount; ++i) {
      for (uint32_t ch = 0; ch < 2; ++ch) {
        const int32_t s = pFrames[2 * i + ch];
        const int32_t a = (s == INT32_MIN) ? INT32_MAX : std::abs(s);
        if (a > peak[ch]) {
          peak[ch] = a;
        }
        const double x = s * scale;
        sumSquares[ch] += x * x;
      }
    }
    frames += frameCount;
  }
};

StereoMeter g_iqMeter;
StereoMeter g_micMeter;
const int32_t* volatile g_pLastIq = nullptr;
const int32_t* volatile g_pLastMic = nullptr;
volatile bool g_iqPassthrough = false;
volatile bool g_afMicLoopback = false;
int32_t g_tone[TONE_PERIOD];

SaiDuplex g_iqSai({
  .sai = SAI1,
  .sampleRate = IQ_RATE,
  .mclkHz = IQ_MCLK,
  .rxIsClockMaster = true,       // SAI1's clock pins on Teensy are the receiver's
  .rxDmaChannel = 0,
  .txDmaChannel = 1,
  .pRxBuffer = g_iqRx,
  .pTxBuffer = g_iqTx,
  .halfFrames = IQ_HALF_FRAMES,
  .dmaIrqPriority = DMA_IRQ_PRIORITY,
});

SaiDuplex g_afSai({
  .sai = SAI2,
  .sampleRate = AF_RATE,
  .mclkHz = AF_MCLK,
  .rxIsClockMaster = false,      // SAI2's clock pins are the transmitter's
  .rxDmaChannel = 3,
  .txDmaChannel = 2,
  .pRxBuffer = g_afRx,
  .pTxBuffer = g_afTx,
  .halfFrames = AF_HALF_FRAMES,
  .dmaIrqPriority = DMA_IRQ_PRIORITY,
});

Sgtl5000 g_iqCodec(Sgtl5000::ADDRESS_DEFAULT);
Sgtl5000 g_afCodec(Sgtl5000::ADDRESS_ALTERNATE);
bool g_afCodecPresent = false;
uint8_t g_iqLineInLevel = 0;

// ---- DMA callbacks (interrupt context) ----

void
onIqRx(void*, const int32_t* pFrames, uint32_t frameCount)
{
  g_iqMeter.add(pFrames, frameCount);
  g_pLastIq = pFrames;
}

void
onIqTx(void*, int32_t* pFrames, uint32_t frameCount)
{
  const int32_t* pIq = g_pLastIq;
  if (g_iqPassthrough && pIq != nullptr) {
    std::memcpy(pFrames, pIq, frameCount * 2 * sizeof(int32_t));
  }
  else {
    std::memset(pFrames, 0, frameCount * 2 * sizeof(int32_t));
  }
}

void
onAfRx(void*, const int32_t* pFrames, uint32_t frameCount)
{
  g_micMeter.add(pFrames, frameCount);
  g_pLastMic = pFrames;
}

void
onAfTx(void*, int32_t* pFrames, uint32_t frameCount)
{
  static uint32_t phase = 0;
  const int32_t* pMic = g_pLastMic;
  if (g_afMicLoopback && pMic != nullptr) {
    std::memcpy(pFrames, pMic, frameCount * 2 * sizeof(int32_t));
    return;
  }
  for (uint32_t i = 0; i < frameCount; ++i) {
    pFrames[2 * i] = g_tone[phase];
    pFrames[2 * i + 1] = g_tone[phase];
    phase = (phase + 1 == TONE_PERIOD) ? 0 : phase + 1;
  }
}

// ---- Reporting ----

/** Formats dB to one decimal place (SDK PRINTF has no %f). */
void
formatDb(char* pOut, size_t size, double db)
{
  if (!(db > -199.9)) {
    std::strncpy(pOut, " -inf", size);
    return;
  }
  const long tenths = std::lround(db * 10.0);
  const long whole = std::labs(tenths) / 10;
  const long frac = std::labs(tenths) % 10;
  char* p = pOut;
  if (tenths < 0) {
    *p++ = '-';
  }
  // Small hand-rolled itoa keeps this independent of newlib-nano printf.
  char digits[12];
  int n = 0;
  long w = whole;
  do {
    digits[n++] = static_cast<char>('0' + (w % 10));
    w /= 10;
  } while (w > 0 && n < 11);
  while (n > 0 && static_cast<size_t>(p - pOut) < size - 3) {
    *p++ = digits[--n];
  }
  *p++ = '.';
  *p++ = static_cast<char>('0' + frac);
  *p = '\0';
}

double
peakDb(int32_t peak)
{
  return (peak <= 0) ? -200.0 : 20.0 * std::log10(peak / 2147483648.0);
}

double
rmsDb(double sumSquares, uint32_t frames)
{
  return (frames == 0 || sumSquares <= 0.0) ? -200.0 : 10.0 * std::log10(sumSquares / frames);
}

StereoMeter
takeMeter(StereoMeter& meter)
{
  taskENTER_CRITICAL(); // masks the DMA IRQs (priority >= configMAX_SYSCALL)
  StereoMeter snapshot = meter;
  meter = StereoMeter{};
  taskEXIT_CRITICAL();
  return snapshot;
}

void
printHelp()
{
  PRINTF("keys: p = IQ passthrough (shield 1 HP), m = tone/mic loopback (shield 2 HP), +/- = IQ line-in gain\r\n");
}

void
statsTask(void*)
{
  TickType_t last = xTaskGetTickCount();
  uint32_t lastIqHalves = g_iqSai.rxHalfCount();
  uint32_t lastAfHalves = g_afSai.txHalfCount();
  for (;;) {
    vTaskDelayUntil(&last, pdMS_TO_TICKS(1000));
    BOARD_LedToggle();

    const uint32_t iqHalves = g_iqSai.rxHalfCount();
    const uint32_t afHalves = g_afSai.txHalfCount();
    const uint32_t iqFps = (iqHalves - lastIqHalves) * IQ_HALF_FRAMES;
    const uint32_t afFps = (afHalves - lastAfHalves) * AF_HALF_FRAMES;
    lastIqHalves = iqHalves;
    lastAfHalves = afHalves;

    const StereoMeter iq = takeMeter(g_iqMeter);
    const StereoMeter mic = takeMeter(g_micMeter);

    char iPk[12], iRms[12], qPk[12], qRms[12], mPk[12];
    formatDb(iPk, sizeof iPk, peakDb(iq.peak[0]));
    formatDb(iRms, sizeof iRms, rmsDb(iq.sumSquares[0], iq.frames));
    formatDb(qPk, sizeof qPk, peakDb(iq.peak[1]));
    formatDb(qRms, sizeof qRms, rmsDb(iq.sumSquares[1], iq.frames));
    formatDb(mPk, sizeof mPk, peakDb(mic.peak[0] > mic.peak[1] ? mic.peak[0] : mic.peak[1]));

    PRINTF("IQ %6lu fps  I pk %s rms %s  Q pk %s rms %s dBFS  err %lu/%lu | AF %5lu fps  mic pk %s  err %lu/%lu | %s %s\r\n",
           (unsigned long)iqFps, iPk, iRms, qPk, qRms,
           (unsigned long)g_iqSai.rxFifoErrors(), (unsigned long)g_iqSai.txFifoErrors(),
           (unsigned long)afFps, mPk,
           (unsigned long)g_afSai.rxFifoErrors(), (unsigned long)g_afSai.txFifoErrors(),
           g_iqPassthrough ? "iq-pass" : "iq-mute",
           !g_afCodecPresent ? "af-absent" : (g_afMicLoopback ? "af-mic" : "af-tone"));
  }
}

void
consoleTask(void*)
{
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(20));
    if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) == 0U) {
      continue;
    }
    const char c = static_cast<char>(LPUART_ReadByte(LPUART6));
    switch (c) {
      case 'p':
        g_iqPassthrough = !g_iqPassthrough;
        PRINTF("IQ passthrough %s\r\n", g_iqPassthrough ? "on" : "off");
        break;
      case 'm':
        g_afMicLoopback = !g_afMicLoopback;
        PRINTF("shield 2: %s\r\n", g_afMicLoopback ? "mic loopback" : "1 kHz tone");
        break;
      case '+':
      case '-':
        if (c == '+' && g_iqLineInLevel < 15) {
          ++g_iqLineInLevel;
        }
        if (c == '-' && g_iqLineInLevel > 0) {
          --g_iqLineInLevel;
        }
        g_iqCodec.setLineInLevel(g_iqLineInLevel, g_iqLineInLevel);
        PRINTF("IQ line-in level %u (+%u.%u dB)\r\n", g_iqLineInLevel,
               (g_iqLineInLevel * 15) / 10, (g_iqLineInLevel * 15) % 10);
        break;
      case 'h':
        printHelp();
        break;
      default:
        break;
    }
  }
}

void
setUpCodec(Sgtl5000& codec, const char* pName, uint32_t rate, uint32_t mclk, bool* pPresent)
{
  uint16_t id = 0;
  status_t status = codec.probe(&id);
  if (status != kStatus_Success) {
    PRINTF("%s (I2C 0x%02X): no reply (status %ld, id 0x%04X)\r\n", pName, codec.address(), (long)status, id);
    *pPresent = false;
    return;
  }
  status = codec.enable(rate, mclk);
  PRINTF("%s (I2C 0x%02X): SGTL5000 rev %u, enable at %lu Hz: %s\r\n", pName, codec.address(), id & 0xFFU,
         (unsigned long)rate, status == kStatus_Success ? "ok" : "FAILED");
  *pPresent = (status == kStatus_Success);
  if (*pPresent) {
    codec.setHeadphoneAttenuation(0x30, 0x30); // -12 dB
    codec.muteHeadphone(false);
  }
}

} // namespace

int
main()
{
  BOARD_InitHardware();
  BOARD_InitCodecI2cPins();
  BOARD_InitSai1Pins();
  BOARD_InitSai2Pins();
  PRINTF("\r\nteensy41 audio test: IQ SAI1 @ %lu Hz, AF SAI2 @ %lu Hz\r\n", (unsigned long)IQ_RATE,
         (unsigned long)AF_RATE);

  for (uint32_t i = 0; i < TONE_PERIOD; ++i) {
    // -12 dBFS
    g_tone[i] = static_cast<int32_t>(0.25 * 2147483647.0 * std::sin(2.0 * M_PI * i / TONE_PERIOD));
  }

  g_iqSai.setRxCallback(onIqRx, nullptr);
  g_iqSai.setTxCallback(onIqTx, nullptr);
  g_afSai.setRxCallback(onAfRx, nullptr);
  g_afSai.setTxCallback(onAfTx, nullptr);

  // The SGTL5000 needs MCLK running before it will answer on I2C, so start
  // the SAIs (which drive MCLK) before talking to the codecs.
  PRINTF("SAI1 start: %s\r\n", g_iqSai.start() ? "ok" : "FAILED");
  PRINTF("SAI2 start: %s\r\n", g_afSai.start() ? "ok" : "FAILED");

  bool iqPresent = false;
  setUpCodec(g_iqCodec, "shield 1 (IQ)", IQ_RATE, IQ_MCLK, &iqPresent);
  setUpCodec(g_afCodec, "shield 2 (AF)", AF_RATE, AF_MCLK, &g_afCodecPresent);
  printHelp();

  xTaskCreate(statsTask, "stats", 1024, nullptr, tskIDLE_PRIORITY + 2, nullptr);
  xTaskCreate(consoleTask, "console", 512, nullptr, tskIDLE_PRIORITY + 1, nullptr);
  vTaskStartScheduler();
  for (;;) {
  }
}

// ---- Fault indication (no debugger on Teensy) ----

namespace {
[[noreturn]] void
trapLedSolid()
{
  __disable_irq();
  BOARD_LedWrite(1);
  for (;;) {
  }
}
} // namespace

extern "C" {

void
vAssertCalled(const char*, int)
{
  trapLedSolid();
}

void
vApplicationMallocFailedHook(void)
{
  trapLedSolid();
}

void
vApplicationStackOverflowHook(TaskHandle_t, char*)
{
  trapLedSolid();
}

void
HardFault_Handler(void)
{
  for (;;) {
    BOARD_LedToggle();
    for (uint32_t i = 0; i < 2000000U; ++i) {
      __NOP(); // not optimised away
    }
  }
}

} // extern "C"
