/*
 * Teensy 4.1 USB audio capture test: streams from a USB Audio 1.0 device on the
 * host port, e.g. a FunCube Pro+ (192 kHz, 16-bit stereo). Plug it in directly,
 * not through a hub.
 *
 * Capture starts by itself. The console (LPUART6, pins 0/1, 115200) prints once
 * a second, with counts since the start or the last 'r':
 *   rate    mean sample rate per USB frame, measured by the Teensy's crystal,
 *           which also clocks the audio shields: its error in ppm is how fast
 *           the device drifts against them. Settles after a minute or so.
 *   missed  USB frames in which no packet was even requested (host too late)
 *   failed  packets requested but not received (bus error)
 *   overrun samples received but overwritten before the reader task got them
 *   gap     longest run of consecutive missed frames
 * All four should stay 0. Counting starts a second into the stream.
 * Keys:
 *   r   reset the counts
 *   b   CPU load on/off: a task just below the USB thread, busy 80% of the time,
 *       standing in for the DSP
 *   x   stop/start capture
 *   v   FunCube: read firmware version and frequency
 *   [ ] FunCube: tune down/up 1 MHz
 *   t   FunCube: retune 200 times as fast as possible, to see whether control
 *       traffic disturbs the stream
 *   h   help
 *
 * The LED toggles once a second while running; solid = FreeRTOS trap,
 * fast flicker = HardFault (as in the bring-up example).
 */
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"

#include <tinyusb/host/tusb.h>
#include <tinyusb/host/usb_host.h>
#include <class/audio/audio_host.h>
#include <usb/host/UsbHidHost.h>

namespace {

// Task priorities. The USB thread is 7 (see core-freertos-usb-host).
constexpr UBaseType_t LOAD_PRIORITY = 6;
constexpr UBaseType_t READER_PRIORITY = 5;
constexpr UBaseType_t CONSOLE_PRIORITY = 1;

constexpr uint32_t SETTLE_PACKETS = 1000;   // not counted: the device sends extra samples at first
constexpr uint32_t READ_FRAMES = CFG_TUH_AUDIO_STREAM_BUFSIZE / 4U; // see UsbAudioIqSource.h

// The FunCube's control interface, used the way FunCubeDongleT does. Also runs the
// USB thread. The audio class driver looks after the stream.
UsbHidHost g_funCube(0x04D8, 0xFB31);

constexpr uint8_t FCD_QUERY = 1;
constexpr uint8_t FCD_SET_FREQUENCY_HZ = 101;
constexpr uint8_t FCD_GET_FREQUENCY_HZ = 102;
constexpr int32_t TUNE_STEP_HZ = 1000000;
constexpr uint32_t RETUNE_COUNT = 200;

/** Written by the USB thread. */
struct CaptureStats
{
  uint32_t settling = SETTLE_PACKETS;
  uint32_t packets = 0;       // received or failed
  uint32_t failed = 0;
  uint64_t samples = 0;       // stereo samples received
  uint32_t uframes = 0;       // USB microframes (125 us) since the last settling packet
  uint32_t usbFrames = 0;     // the same in frames, rounded: one packet is due in each
  uint32_t longestGap = 0;
  uint16_t smallest = UINT16_MAX;
  uint16_t largest = 0;
};

/** Written by the reader task. */
struct LevelStats
{
  int32_t peak[2] = { 0, 0 };
  uint64_t sumSquares[2] = { 0, 0 };
  uint32_t samples = 0;
};

CaptureStats g_capture;
LevelStats g_level;
uint64_t g_received = 0;      // since capture started, for finding overruns
uint64_t g_consumed = 0;
uint64_t g_overrunBase = 0;
int16_t g_samples[READ_FRAMES * 2];

volatile bool g_mounted = false;
volatile bool g_running = false;
volatile bool g_load = false;
volatile uint8_t g_device = 0;
volatile uint8_t g_stream = 0;

// ---- Starting and stopping ----

bool
startCapture()
{
  g_capture = CaptureStats{};
  g_received = 0;
  g_consumed = 0;
  g_overrunBase = 0;
  return tuh_audio_configure(g_device, g_stream, 0) && tuh_audio_start(g_device, g_stream);
}

/** Finds the 16-bit stereo capture stream, whose first configuration is used. */
bool
selectStream(uint8_t device)
{
  for (uint8_t stream = 0; stream < tuh_audio_stream_count(device); ++stream) {
    tuh_audio_stream_config_t config = {};
    if (!tuh_audio_stream_exists(device, stream) || tuh_audio_stream_direction(device, stream) != TUH_AUDIO_STREAM_CAPTURE
        || !tuh_audio_config_get(device, stream, 0, &config)) {
      continue;
    }
    PRINTF("capture stream %u: %u Hz, %u ch, format %u\r\n", stream, (unsigned)config.sample_rate, config.channels,
           (unsigned)config.format);
    if (config.channels == 2 && config.format == TUH_AUDIO_FORMAT_S16_LE) {
      g_device = device;
      g_stream = stream;
      return true;
    }
  }
  return false;
}

// ---- Tasks ----

/** Empties TinyUSB's FIFO every millisecond, as an IQ source would, and measures levels. */
void
readerTask(void*)
{
  for (;;) {
    vTaskDelay(1);
    if (!g_running) {
      continue;
    }
    uint32_t count;
    while ((count = tuh_audio_read(g_device, g_stream, g_samples, READ_FRAMES)) > 0) {
      LevelStats block;
      for (uint32_t i = 0; i < count; ++i) {
        for (uint32_t ch = 0; ch < 2; ++ch) {
          const int32_t s = g_samples[2 * i + ch];
          block.peak[ch] = (std::abs(s) > block.peak[ch]) ? std::abs(s) : block.peak[ch];
          block.sumSquares[ch] += static_cast<uint32_t>(s * s);
        }
      }
      taskENTER_CRITICAL();
      g_consumed += count;
      g_level.samples += count;
      for (uint32_t ch = 0; ch < 2; ++ch) {
        g_level.peak[ch] = (block.peak[ch] > g_level.peak[ch]) ? block.peak[ch] : g_level.peak[ch];
        g_level.sumSquares[ch] += block.sumSquares[ch];
      }
      taskEXIT_CRITICAL();
    }
  }
}

/** Busy for 4 ms in every 5. */
void
loadTask(void*)
{
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&last, pdMS_TO_TICKS(5));
    if (g_load) {
      while (xTaskGetTickCount() - last < pdMS_TO_TICKS(4)) {
      }
    }
  }
}

/** dBFS to one decimal place (neither PRINTF nor nano printf has %f here). */
void
formatDb(char* pOut, size_t size, double fullScaleRatio)
{
  if (fullScaleRatio <= 0.0) {
    std::snprintf(pOut, size, "-inf");
    return;
  }
  const long tenths = std::lround(200.0 * std::log10(fullScaleRatio));
  std::snprintf(pOut, size, "%s%ld.%ld", tenths < 0 ? "-" : "", std::labs(tenths) / 10, std::labs(tenths) % 10);
}

/** Samples received but neither read nor waiting in the FIFO. Call in a critical section. */
uint64_t
overrunSamples()
{
  const uint64_t accounted = g_consumed + tuh_audio_read_available(g_device, g_stream);
  return (g_received > accounted) ? g_received - accounted : 0;
}

void
report()
{
  taskENTER_CRITICAL();
  const CaptureStats capture = g_capture;
  const LevelStats level = g_level;
  const uint64_t overrun = overrunSamples() - g_overrunBase;
  g_level = LevelStats{};
  taskEXIT_CRITICAL();

  if (capture.packets == 0) {
    PRINTF(capture.settling < SETTLE_PACKETS ? "settling\r\n" : "no packets\r\n");
    return;
  }
  const uint32_t usbFrames = capture.usbFrames;
  const int32_t missed = static_cast<int32_t>(usbFrames - capture.packets);
  const uint32_t received = capture.packets - capture.failed;
  const double rate = (received == 0) ? 0.0 : 1000.0 * static_cast<double>(capture.samples) / received;
  const long centiHz = std::lround(rate * 100.0);
  const long tenthsPpm = std::lround((rate / 192000.0 - 1.0) * 1e7);

  char peak[2][12];
  char rms[2][12];
  for (uint32_t ch = 0; ch < 2; ++ch) {
    formatDb(peak[ch], sizeof(peak[ch]), level.peak[ch] / 32768.0);
    formatDb(rms[ch], sizeof(rms[ch]),
             level.samples == 0 ? 0.0 : std::sqrt(static_cast<double>(level.sumSquares[ch]) / level.samples) / 32768.0);
  }
  PRINTF("%us rate %u.%02u Hz (%s%u.%u ppm) pkt %u-%u B | missed %d failed %u overrun %u gap %u"
         " | I pk %s rms %s Q pk %s rms %s dBFS%s\r\n",
         (unsigned)(usbFrames / 1000), (unsigned)(centiHz / 100), (unsigned)(centiHz % 100), tenthsPpm < 0 ? "-" : "+",
         (unsigned)(std::labs(tenthsPpm) / 10), (unsigned)(std::labs(tenthsPpm) % 10), capture.smallest, capture.largest,
         (int)missed, (unsigned)capture.failed, (unsigned)overrun, (unsigned)capture.longestGap, peak[0], rms[0], peak[1],
         rms[1], g_load ? " | load" : "");
}

// ---- FunCube control ----

/** Sends a command with a 32-bit argument and gets its reply: command, 1 if OK, data. */
bool
funCubeCommand(uint8_t command, uint32_t argument, uint8_t (&reply)[65])
{
  uint8_t request[65] = {
    0, // report ID: none
    command,
    static_cast<uint8_t>(argument), static_cast<uint8_t>(argument >> 8),
    static_cast<uint8_t>(argument >> 16), static_cast<uint8_t>(argument >> 24)
  };
  size_t count = 0;
  ResultCode rc = g_funCube.write(request, sizeof(request), &count);
  if (rc != ResultCode::OK) {
    PRINTF("FunCube: command %u write failed (code %d)\r\n", command, static_cast<int>(rc));
    return false;
  }
  rc = g_funCube.read(reply, sizeof(reply), &count);
  if (rc != ResultCode::OK || count < 6) {
    PRINTF("FunCube: command %u read failed (code %d, %u bytes)\r\n", command, static_cast<int>(rc), (unsigned)count);
    return false;
  }
  if (reply[0] != command || reply[1] != 1) {
    PRINTF("FunCube: command %u refused (reply %u %u)\r\n", command, reply[0], reply[1]);
    return false;
  }
  return true;
}

bool
funCubeFrequency(uint8_t command, uint32_t argument, uint32_t* pHz)
{
  uint8_t reply[65] = {};
  if (!funCubeCommand(command, argument, reply)) {
    return false;
  }
  *pHz = reply[2] | (reply[3] << 8) | (reply[4] << 16) | (static_cast<uint32_t>(reply[5]) << 24);
  return true;
}

void
printFunCube()
{
  uint8_t reply[65] = {};
  uint32_t hz = 0;
  if (funCubeCommand(FCD_QUERY, 0, reply) && funCubeFrequency(FCD_GET_FREQUENCY_HZ, 0, &hz)) {
    reply[64] = 0;
    PRINTF("FunCube: \"%s\", frequency %u Hz\r\n", reinterpret_cast<const char*>(reply + 2), (unsigned)hz);
  }
}

void
tuneFunCube(int32_t stepHz)
{
  uint32_t hz = 0;
  if (!funCubeFrequency(FCD_GET_FREQUENCY_HZ, 0, &hz)) {
    return;
  }
  const uint32_t target = hz + stepHz;
  uint32_t set = 0;
  if (funCubeFrequency(FCD_SET_FREQUENCY_HZ, target, &set) && funCubeFrequency(FCD_GET_FREQUENCY_HZ, 0, &hz)) {
    PRINTF("FunCube: asked for %u Hz, set %u Hz, reads back %u Hz\r\n", (unsigned)target, (unsigned)set, (unsigned)hz);
  }
}

void
retuneTest()
{
  uint32_t original = 0;
  if (!funCubeFrequency(FCD_GET_FREQUENCY_HZ, 0, &original)) {
    return;
  }
  const TickType_t start = xTaskGetTickCount();
  uint32_t done = 0;
  for (; done < RETUNE_COUNT; ++done) {
    const uint32_t target = original + ((done % 2 == 0) ? 100000 : 0); // ends on the original
    uint32_t set = 0;
    if (!funCubeFrequency(FCD_SET_FREQUENCY_HZ, target, &set)) {
      break;
    }
  }
  PRINTF("FunCube: %u of %u retunes OK in %u ms\r\n", (unsigned)done, (unsigned)RETUNE_COUNT,
         (unsigned)pdTICKS_TO_MS(xTaskGetTickCount() - start));
}

void
printHelp()
{
  PRINTF("keys: r = reset counts, b = CPU load on/off, x = stop/start capture, h = help\r\n"
         "      v = FunCube version + frequency, [ ] = tune -/+ 1 MHz, t = retune test\r\n");
}

void
handleKey(char key)
{
  switch (key) {
    case 'r':
      taskENTER_CRITICAL();
      g_capture = CaptureStats{};
      g_overrunBase = overrunSamples();
      taskEXIT_CRITICAL();
      PRINTF("counts reset\r\n");
      break;
    case 'b':
      g_load = !g_load;
      PRINTF("CPU load %s\r\n", g_load ? "on" : "off");
      break;
    case 'x':
      if (!g_mounted) {
        PRINTF("no device\r\n");
      }
      else if (g_running) {
        PRINTF("stopping: %s\r\n", tuh_audio_stop(g_device, g_stream) ? "ok" : "FAILED");
      }
      else {
        PRINTF("starting: %s\r\n", startCapture() ? "ok" : "FAILED");
      }
      break;
    case 'v':
      printFunCube();
      break;
    case '[':
      tuneFunCube(-TUNE_STEP_HZ);
      break;
    case ']':
      tuneFunCube(TUNE_STEP_HZ);
      break;
    case 't':
      retuneTest();
      break;
    case 'h':
      printHelp();
      break;
    default:
      break;
  }
}

/**
 * Reports a device once it is mounted, by when the audio driver has accepted it or not.
 * If not, dumps the configuration descriptor to find out why.
 */
void
checkDevice()
{
  static bool s_reported = false;
  const bool present = tuh_mounted(1);
  if (present == s_reported) {
    return;
  }
  s_reported = present;
  if (!present) {
    PRINTF("device gone\r\n");
    return;
  }
  uint16_t vid = 0;
  uint16_t pid = 0;
  tuh_vid_pid_get(1, &vid, &pid);
  PRINTF("device %04X:%04X mounted, audio %s\r\n", vid, pid, tuh_audio_mounted(0) ? "accepted" : "NOT accepted");
  if (tuh_audio_mounted(0)) {
    return;
  }
  static uint8_t s_descriptor[CFG_TUH_ENUMERATION_BUFSIZE];
  if (tuh_descriptor_get_configuration_sync(1, 0, s_descriptor, sizeof(s_descriptor)) != XFER_RESULT_SUCCESS) {
    PRINTF("can't read its configuration descriptor\r\n");
    return;
  }
  const uint32_t total = s_descriptor[2] | (s_descriptor[3] << 8);
  // One descriptor per line
  for (uint32_t offset = 0; offset < total && offset < sizeof(s_descriptor) && s_descriptor[offset] >= 2;) {
    const uint32_t next = offset + s_descriptor[offset];
    for (; offset < next && offset < sizeof(s_descriptor); ++offset) {
      PRINTF(" %02X", s_descriptor[offset]);
    }
    PRINTF("\r\n");
  }
}

void
consoleTask(void*)
{
  // Starts the USB thread. Reports "not mounted" as nothing has enumerated yet.
  (void)g_funCube.open();

  TickType_t lastReport = xTaskGetTickCount();
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(20));
    checkDevice();
    if (xTaskGetTickCount() - lastReport >= pdMS_TO_TICKS(1000)) {
      lastReport = xTaskGetTickCount();
      BOARD_LedToggle();
      if (g_running) {
        report();
      }
    }
    if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) != 0U) {
      handleKey(static_cast<char>(LPUART_ReadByte(LPUART6)));
    }
  }
}

} // namespace

// ---- TinyUSB audio host callbacks (USB thread) ----

extern "C" {

void
tuh_audio_mount_cb(uint8_t device)
{
  PRINTF("audio device mounted\r\n");
  if (!selectStream(device)) {
    PRINTF("no 16-bit stereo capture stream\r\n");
    return;
  }
  g_mounted = true;
  if (!startCapture()) {
    PRINTF("capture start FAILED\r\n");
  }
}

void
tuh_audio_umount_cb(uint8_t)
{
  g_mounted = false;
  g_running = false;
  PRINTF("audio device gone\r\n");
}

void
tuh_audio_event_cb(uint8_t, uint8_t, tuh_audio_event_t event, tusb_xfer_result_t result)
{
  switch (event) {
    case TUH_AUDIO_EVENT_START_COMPLETE:
      g_running = (result == XFER_RESULT_SUCCESS);
      PRINTF("capture %s (result %d)\r\n", g_running ? "started" : "start FAILED", static_cast<int>(result));
      break;
    case TUH_AUDIO_EVENT_STOP_COMPLETE:
      g_running = false;
      PRINTF("capture stopped\r\n");
      break;
    case TUH_AUDIO_EVENT_XFER_FAILED:
      g_running = false;
      PRINTF("capture gave up after repeated failures (result %d); x to restart\r\n", static_cast<int>(result));
      break;
  }
}

/** Once per packet, i.e. every USB frame (1 ms); byteCount is 0 if the packet was lost. */
void
tuh_audio_capture_cb(uint8_t, uint8_t, uint16_t byteCount)
{
  // The controller's 14-bit microframe counter wraps every 2 s. (TinyUSB's
  // hcd_frame_number() goes wrong with its short frame list, so isn't used.)
  static uint32_t s_lastIndex = 0;
  const uint32_t index = USB2->FRINDEX & 0x3FFFU;
  const uint32_t elapsed = (index - s_lastIndex) & 0x3FFFU;
  s_lastIndex = index;

  taskENTER_CRITICAL(); // the console task may be resetting these
  g_received += byteCount / 4U;
  CaptureStats& c = g_capture;
  if (c.settling > 0) {
    --c.settling;
  }
  else {
    // Rounding to the nearest frame tolerates this thread being up to half a frame late.
    c.uframes += elapsed;
    const uint32_t usbFrames = (c.uframes + 4U) / 8U;
    if (usbFrames > c.usbFrames + 1U + c.longestGap) {
      c.longestGap = usbFrames - c.usbFrames - 1U;
    }
    c.usbFrames = usbFrames;
    ++c.packets;
    if (byteCount == 0) {
      ++c.failed;
    }
    else {
      c.samples += byteCount / 4U;
      c.smallest = (byteCount < c.smallest) ? byteCount : c.smallest;
      c.largest = (byteCount > c.largest) ? byteCount : c.largest;
    }
  }
  taskEXIT_CRITICAL();
}

} // extern "C"

int
main()
{
  BOARD_InitHardware();
  PRINTF("\r\nteensy41 USB audio capture test\r\n");
  PRINTF("USB host init: %s\r\n", USB_Host_Init() ? "ok" : "FAILED");
  printHelp();

  xTaskCreate(loadTask, "load", 256, nullptr, LOAD_PRIORITY, nullptr);
  xTaskCreate(readerTask, "reader", 512, nullptr, READER_PRIORITY, nullptr);
  xTaskCreate(consoleTask, "console", 1024, nullptr, CONSOLE_PRIORITY, nullptr);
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
