/*
 * Teensy 4.1 USB host test: TinyUSB on the host port (USB2).
 *
 * Reports every device that appears or goes, and drives a SoftRock (Si570
 * firmware, 16C0:05DC) through the shared UsbHost class that the radio uses.
 *
 * Console: LPUART6, pins 0/1, 115200. Keys:
 *   l   list devices
 *   d   dump each device's interfaces, endpoints and audio formats
 *   s   SoftRock: read firmware version and frequency
 *   [ ] SoftRock: tune down/up 10 kHz
 *   h   help
 *
 * The LED toggles once a second while running; solid = FreeRTOS trap,
 * fast flicker = HardFault (as in the bring-up example).
 */
#include <cstddef>
#include <cstdint>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_lpuart.h"

#include <tinyusb/host/tusb.h>
#include <tinyusb/host/usb_host.h>
#include <tinyusb/host/usbh.h>
#include <usb/host/UsbHost.h>

namespace {

constexpr uint16_t SOFTROCK_VID = 0x16C0;
constexpr uint16_t SOFTROCK_PID = 0x05DC;
constexpr uint8_t SOFTROCK_VERSION = 0x00;
constexpr uint8_t SOFTROCK_SET_FREQUENCY = 0x32;
constexpr uint8_t SOFTROCK_GET_FREQUENCY = 0x3A;
constexpr int32_t TUNE_STEP_HZ = 10000;

constexpr uint8_t LAST_ADDRESS = CFG_TUH_DEVICE_MAX + CFG_TUH_HUB; // hubs are numbered last

UsbHost g_softRock(SOFTROCK_VID, SOFTROCK_PID);
bool g_present[LAST_ADDRESS + 1] = {};
uint8_t g_descriptor[1024];

const char*
speedName(tusb_speed_t speed)
{
  switch (speed) {
    case TUSB_SPEED_LOW:  return "low";
    case TUSB_SPEED_FULL: return "full";
    case TUSB_SPEED_HIGH: return "high";
    default:              return "?";
  }
}

uint16_t
le16(const uint8_t* p)
{
  return static_cast<uint16_t>(p[0] | (p[1] << 8));
}

uint32_t
le24(const uint8_t* p)
{
  return p[0] | (p[1] << 8) | (static_cast<uint32_t>(p[2]) << 16);
}

void
printDevice(uint8_t address)
{
  uint16_t vid = 0;
  uint16_t pid = 0;
  tuh_vid_pid_get(address, &vid, &pid);
  PRINTF("device %u: %04X:%04X, %s speed%s\r\n", address, vid, pid, speedName(tuh_speed_get(address)),
         (vid == SOFTROCK_VID && pid == SOFTROCK_PID) ? " (SoftRock)" : "");
}

/** Reports devices that came or went since the last call. */
void
checkDevices()
{
  for (uint8_t address = 1; address <= LAST_ADDRESS; ++address) {
    const bool present = tuh_mounted(address);
    if (present == g_present[address]) {
      continue;
    }
    g_present[address] = present;
    if (present) {
      PRINTF("+ ");
      printDevice(address);
    }
    else {
      PRINTF("- device %u gone\r\n", address);
    }
  }
}

void
listDevices()
{
  bool any = false;
  for (uint8_t address = 1; address <= LAST_ADDRESS; ++address) {
    if (tuh_mounted(address)) {
      printDevice(address);
      any = true;
    }
  }
  if (!any) {
    PRINTF("no devices\r\n");
  }
}

/** USB Audio 1.0 Type I format descriptor: channels, bits and sample rates. */
void
printAudioFormat(const uint8_t* p, uint8_t length)
{
  PRINTF("      format: %u ch, %u bits,", p[4], p[6]);
  const uint8_t rateCount = p[7];
  if (rateCount == 0 && length >= 14) {
    PRINTF(" %u-%u Hz", (unsigned)le24(p + 8), (unsigned)le24(p + 11));
  }
  for (uint8_t i = 0; i < rateCount && 8U + 3U * (i + 1U) <= length; ++i) {
    PRINTF(" %u", (unsigned)le24(p + 8 + 3 * i));
  }
  PRINTF("\r\n");
}

void
printEndpoint(const uint8_t* p)
{
  static const char* const types[] = { "control", "isochronous", "bulk", "interrupt" };
  static const char* const syncs[] = { "no sync", "async", "adaptive", "sync" };
  const uint8_t type = p[3] & 3U;
  const uint16_t packet = le16(p + 4);
  PRINTF("    endpoint %02X: %s%s%s, %u bytes x%u, interval %u\r\n", p[2], types[type],
         type == 1 ? " " : "", type == 1 ? syncs[(p[3] >> 2) & 3U] : "",
         packet & 0x7FFU, ((packet >> 11) & 3U) + 1U, p[6]);
}

void
dumpDevice(uint8_t address)
{
  printDevice(address);
  if (tuh_descriptor_get_configuration_sync(address, 0, g_descriptor, 9) != XFER_RESULT_SUCCESS) {
    PRINTF("  can't read configuration descriptor\r\n");
    return;
  }
  uint16_t total = le16(g_descriptor + 2);
  if (total > sizeof(g_descriptor)) {
    PRINTF("  descriptor is %u bytes, showing the first %u\r\n", total, (unsigned)sizeof(g_descriptor));
    total = sizeof(g_descriptor);
  }
  if (tuh_descriptor_get_configuration_sync(address, 0, g_descriptor, total) != XFER_RESULT_SUCCESS) {
    PRINTF("  can't read configuration descriptor\r\n");
    return;
  }

  uint8_t interfaceClass = 0;
  uint8_t interfaceSubclass = 0;
  for (uint16_t offset = 0; offset + 2U <= total;) {
    const uint8_t* p = g_descriptor + offset;
    const uint8_t length = p[0];
    if (length < 2 || offset + length > total) {
      break;
    }
    if (p[1] == TUSB_DESC_INTERFACE && length >= 9) {
      interfaceClass = p[5];
      interfaceSubclass = p[6];
      PRINTF("  interface %u alt %u: class %02X.%02X.%02X\r\n", p[2], p[3], p[5], p[6], p[7]);
    }
    else if (p[1] == TUSB_DESC_ENDPOINT && length >= 7) {
      printEndpoint(p);
    }
    else if (p[1] == TUSB_DESC_CS_INTERFACE && interfaceClass == TUSB_CLASS_AUDIO && interfaceSubclass == 2
             && length >= 8 && p[2] == 2 && p[3] == 1) {
      printAudioFormat(p, length);
    }
    offset += length;
  }
}

void
dumpDevices()
{
  for (uint8_t address = 1; address <= LAST_ADDRESS; ++address) {
    if (tuh_mounted(address)) {
      dumpDevice(address);
    }
  }
}

// ---- SoftRock: frequencies are the Si570's (4x) in MHz as 11.21 fixed point ----

bool
readFrequency(uint32_t* pHz)
{
  uint8_t data[4] = {};
  size_t count = 0;
  const ResultCode rc = g_softRock.read(SOFTROCK_GET_FREQUENCY, 0, 0, data, sizeof(data), &count);
  if (rc != ResultCode::OK || count != sizeof(data)) {
    PRINTF("SoftRock: frequency read failed (code %d, %u bytes)\r\n", static_cast<int>(rc), (unsigned)count);
    return false;
  }
  const uint64_t fixed = le24(data) | (static_cast<uint32_t>(data[3]) << 24);
  *pHz = static_cast<uint32_t>((fixed * 1000000U + (1U << 22)) >> 23);
  return true;
}

void
printSoftRock()
{
  uint8_t version[2] = {};
  size_t count = 0;
  const ResultCode rc = g_softRock.read(SOFTROCK_VERSION, 0x0E00, 0, version, sizeof(version), &count);
  if (rc != ResultCode::OK || count != sizeof(version)) {
    PRINTF("SoftRock: version read failed (code %d, %u bytes)\r\n", static_cast<int>(rc), (unsigned)count);
    return;
  }
  uint32_t hz = 0;
  if (readFrequency(&hz)) {
    PRINTF("SoftRock: firmware %u.%u, frequency %u Hz\r\n", version[1], version[0], (unsigned)hz);
  }
}

void
tuneSoftRock(int32_t stepHz)
{
  uint32_t hz = 0;
  if (!readFrequency(&hz)) {
    return;
  }
  const uint32_t target = hz + stepHz;
  const auto fixed = static_cast<uint32_t>(((static_cast<uint64_t>(target) << 23) + 500000U) / 1000000U);
  const uint8_t data[4] = {
    static_cast<uint8_t>(fixed), static_cast<uint8_t>(fixed >> 8),
    static_cast<uint8_t>(fixed >> 16), static_cast<uint8_t>(fixed >> 24)
  };
  size_t written = 0;
  const ResultCode rc = g_softRock.write(SOFTROCK_SET_FREQUENCY, 0, 0, data, sizeof(data), &written);
  if (rc != ResultCode::OK || written != sizeof(data)) {
    PRINTF("SoftRock: tune failed (code %d, %u bytes)\r\n", static_cast<int>(rc), (unsigned)written);
    return;
  }
  if (readFrequency(&hz)) {
    PRINTF("SoftRock: asked for %u Hz, reads back %u Hz\r\n", (unsigned)target, (unsigned)hz);
  }
}

void
printHelp()
{
  PRINTF("keys: l = list, d = dump descriptors, s = SoftRock status, [ ] = SoftRock -/+ 10 kHz, h = help\r\n");
}

void
handleKey(char key)
{
  switch (key) {
    case 'l': listDevices(); break;
    case 'd': dumpDevices(); break;
    case 's': printSoftRock(); break;
    case '[': tuneSoftRock(-TUNE_STEP_HZ); break;
    case ']': tuneSoftRock(TUNE_STEP_HZ); break;
    case 'h': printHelp(); break;
    default: break;
  }
}

void
testTask(void*)
{
  // Starts the USB host thread. Reports "not mounted" as nothing has enumerated yet.
  (void)g_softRock.open();

  TickType_t lastBlink = xTaskGetTickCount();
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(20));
    if (xTaskGetTickCount() - lastBlink >= pdMS_TO_TICKS(1000)) {
      lastBlink = xTaskGetTickCount();
      BOARD_LedToggle();
    }
    checkDevices();
    if ((LPUART_GetStatusFlags(LPUART6) & kLPUART_RxDataRegFullFlag) != 0U) {
      handleKey(static_cast<char>(LPUART_ReadByte(LPUART6)));
    }
  }
}

} // namespace

int
main()
{
  BOARD_InitHardware();
  PRINTF("\r\nteensy41 USB host test\r\n");
  PRINTF("USB host init: %s\r\n", USB_Host_Init() ? "ok" : "FAILED");
  printHelp();

  xTaskCreate(testTask, "test", 1024, nullptr, tskIDLE_PRIORITY + 1, nullptr);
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
