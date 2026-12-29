#include "teensy41/diagnostics/Diagnostics.h"

#include "FreeRTOS.h"
#include "task.h"

#include <algorithm>
#include <cstring>

#include "board.h"
#include "fsl_debug_console.h"

namespace {

// The profiler's: samples per 64 bytes of code, or it would need too much memory (24 KB)
constexpr uint32_t PROFILE_HZ = 9973;        // a prime, not to keep step with anything
constexpr uint32_t ITCM_SIZE = 0x20000U;     // code is there, at address 0, and in flash
constexpr uint32_t FLASH_SIZE = 0xA0000U;    // as much of it as is profiled
constexpr uint32_t BUCKET_SHIFT = 6;
constexpr uint32_t BUCKETS = (ITCM_SIZE + FLASH_SIZE) >> BUCKET_SHIFT;
BOARD_OCRAM_BSS uint16_t g_profile[BUCKETS];
volatile uint32_t g_profileOther = 0;        // code anywhere else
volatile uint32_t g_profileInterrupts = 0;   // of all the samples, those in interrupts
volatile uint32_t g_profileSamples = 0;
volatile bool g_profiling = false;

constexpr uint32_t MAX_WATCHED = 4;
const volatile uint32_t* g_pWatched = nullptr;
volatile uint32_t g_watchedCount = 0;
uint32_t g_watchedValues[MAX_WATCHED];

const char* const* g_pTaskNames = nullptr;
volatile TickType_t g_mainAlive = 0;
volatile TickType_t g_watchdogAlive = 0;

// The linker script's
extern "C" const uint32_t __itcm_end__[];
extern "C" const uint32_t __text_start__[];
extern "C" const uint32_t __etext[];

uint32_t
flashStart()
{
  return reinterpret_cast<uint32_t>(__text_start__) & ~((1U << BUCKET_SHIFT) - 1U);
}

uint32_t
bucketOf(uint32_t address)
{
  return (address < ITCM_SIZE ? address : address - flashStart() + ITCM_SIZE) >> BUCKET_SHIFT;
}

uint32_t
addressOf(uint32_t bucket)
{
  const uint32_t offset = bucket << BUCKET_SHIFT;
  return offset < ITCM_SIZE ? offset : offset - ITCM_SIZE + flashStart();
}

/** Whether a word from a stack could be a return address: is it just after a call? */
bool
isReturnAddress(uint32_t word)
{
  constexpr uint32_t ITCM_START = 0x20U;
  const bool isCode = (word > ITCM_START + 4U && word <= reinterpret_cast<uint32_t>(__itcm_end__))
                      || (word > flashStart() + 4U && word < reinterpret_cast<uint32_t>(__etext));
  if ((word & 1U) == 0 || !isCode) {
    return false;
  }
  const auto* pReturn = reinterpret_cast<const uint16_t*>(word - 1U);
  const bool isBl = (pReturn[-2] & 0xF800U) == 0xF000U && (pReturn[-1] & 0xD000U) == 0xD000U;
  const bool isBlx = (pReturn[-1] & 0xFF87U) == 0x4780U;
  return isBl || isBlx;
}

/** Prints what look like return addresses in a stack, innermost first. */
void
printCallers(const uint32_t* pStack)
{
  constexpr uint32_t DTCM_END = 0x20020000U;
  for (uint32_t i = 0, found = 0; i < 400 && found < 16 && reinterpret_cast<uint32_t>(pStack + i) < DTCM_END; ++i) {
    if (isReturnAddress(pStack[i])) {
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

/** Outranks everything else, to report when the main task gets nowhere. */
void
watchdogTask(void*)
{
  for (uint32_t seconds = 1;; ++seconds) {
    vTaskDelay(pdMS_TO_TICKS(1000));
    g_watchdogAlive = xTaskGetTickCount();
    if (seconds % 3 == 0 && xTaskGetTickCount() - g_mainAlive >= pdMS_TO_TICKS(3000)) {
      PRINTF("STUCK\r\n");
      for (const char* const* ppName = g_pTaskNames; *ppName != nullptr; ++ppName) {
        printTask(*ppName);
      }
    }
  }
}

void
setPitRate(uint32_t hz)
{
  PIT->CHANNEL[0].TCTRL = 0; // LDVAL only loads on a restart (and the boot ROM leaves it running)
  PIT->CHANNEL[0].LDVAL = CLOCK_GetFreq(kCLOCK_PerClk) / hz - 1U;
  PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
  PIT->CHANNEL[0].TCTRL = PIT_TCTRL_TIE_MASK | PIT_TCTRL_TEN_MASK;
}

/** A timer interrupt every second that nothing but a fault or cpsid can hold off. */
void
startBlockedMonitor()
{
  CLOCK_EnableClock(kCLOCK_Pit);
  PIT->MCR = 0;
  setPitRate(1);
  NVIC_SetPriority(PIT_IRQn, 0); // so it mustn't call FreeRTOS
  NVIC_EnableIRQ(PIT_IRQn);
}

} // namespace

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
reportFault(const uint32_t* pFrame, const uint32_t* pSaved)
{
  PRINTF("\r\nFAULT: pc %x lr %x CFSR %x HFSR %x BFAR %x MMFAR %x, callers", (unsigned)pFrame[6], (unsigned)pFrame[5],
         (unsigned)SCB->CFSR, (unsigned)SCB->HFSR, (unsigned)SCB->BFAR, (unsigned)SCB->MMFAR);
  printCallers(pFrame + 8);
  PRINTF("  r0 %x r1 %x r2 %x r3 %x r12 %x sp %x xpsr %x", (unsigned)pFrame[0], (unsigned)pFrame[1], (unsigned)pFrame[2],
         (unsigned)pFrame[3], (unsigned)pFrame[4], (unsigned)pFrame, (unsigned)pFrame[7]);
  for (uint32_t i = 0; i < 8; ++i) {
    PRINTF(" r%u %x", (unsigned)(i + 4U), (unsigned)pSaved[i]);
  }
  PRINTF("\r\n");
  if (g_watchedCount != 0) {
    PRINTF("  watched %x: now %x %x, was %x %x\r\n", (unsigned)g_pWatched, (unsigned)g_pWatched[0], (unsigned)g_pWatched[1],
           (unsigned)g_watchedValues[0], (unsigned)g_watchedValues[1]);
  }
  flicker();
}

/** pFrame: what the timer interrupted. */
__attribute__((used)) void
reportBlocked(const uint32_t* pFrame)
{
  static TickType_t s_lastAlive = 0;
  static uint32_t s_blockedSeconds = 0;
  static uint32_t s_sinceSecond = 0;
  PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
  for (uint32_t i = 0; i < g_watchedCount; ++i) {
    if (g_pWatched[i] != g_watchedValues[i]) {
      PRINTF("\r\nOVERWRITTEN: %x was %x, now %x; in exception %u, pc %x lr %x r0 %x r1 %x r2 %x r3 %x r12 %x\r\n around it:",
             (unsigned)(g_pWatched + i), (unsigned)g_watchedValues[i], (unsigned)g_pWatched[i],
             (unsigned)(pFrame[7] & 0x1FFU), (unsigned)pFrame[6], (unsigned)pFrame[5], (unsigned)pFrame[0],
             (unsigned)pFrame[1], (unsigned)pFrame[2], (unsigned)pFrame[3], (unsigned)pFrame[4]);
      for (int32_t w = -8; w < 8; ++w) {
        PRINTF(" %x", (unsigned)g_pWatched[static_cast<int32_t>(i) + w]);
      }
      PRINTF("\r\n callers");
      printCallers(pFrame + 8);
      printTask("USB Host");
      printTask("client");
      printTask("RadioTransport");
      flicker();
    }
  }
  if (g_profiling) {
    const uint32_t bucket = bucketOf(pFrame[6]);
    if (bucket < BUCKETS) {
      g_profile[bucket] = g_profile[bucket] + 1U;
    }
    else {
      g_profileOther = g_profileOther + 1U;
    }
    g_profileInterrupts = g_profileInterrupts + (((pFrame[7] & 0x1FFU) != 0) ? 1U : 0U);
    g_profileSamples = g_profileSamples + 1U;
    __DSB();
    return;
  }
  if (g_watchedCount != 0) {
    // Running fast, but the rest is for once a second
    s_sinceSecond = s_sinceSecond + 1U;
    if (s_sinceSecond < PROFILE_HZ) {
      __DSB();
      return;
    }
    s_sinceSecond = 0;
  }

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
  __asm volatile("tst lr, #4 \n ite eq \n mrseq r0, msp \n mrsne r0, psp \n push {r4-r11} \n mov r1, sp \n b reportFault");
}

} // extern "C"

namespace teensy41::diagnostics {

void
start(const char* const* pTaskNames)
{
  g_pTaskNames = pTaskNames;
  startBlockedMonitor();
  xTaskCreate(watchdogTask, "watchdog", 512, nullptr, 8, nullptr);
}

void
alive()
{
  g_mainAlive = xTaskGetTickCount();
}

void
printMemory()
{
  PRINTF("unused stack (words):");
  for (const char* const* ppName = g_pTaskNames; *ppName != nullptr; ++ppName) {
    if (const TaskHandle_t task = xTaskGetHandle(*ppName)) {
      PRINTF(" %s %u", *ppName, (unsigned)uxTaskGetStackHighWaterMark(task));
    }
  }
  PRINTF("; free heap %u bytes\r\n", (unsigned)xPortGetFreeHeapSize());
}

uint32_t
takeCpuLoad()
{
  // 32-bit cycle counts, so differences are right for up to 7 s
  static uint32_t s_lastTotal = 0;
  static uint32_t s_lastIdle = 0;
  const uint32_t total = portGET_RUN_TIME_COUNTER_VALUE();
  const auto idle = static_cast<uint32_t>(ulTaskGetIdleRunTimeCounter());
  const uint32_t elapsed = total - s_lastTotal;
  const uint32_t idled = idle - s_lastIdle;
  s_lastTotal = total;
  s_lastIdle = idle;
  return (elapsed == 0 || idled > elapsed) ? 0 : 100U - static_cast<uint32_t>(100ULL * idled / elapsed);
}

void
profile(uint32_t seconds)
{
  constexpr uint32_t LINES = 48;
  constexpr uint32_t PER_LINE = 8;
  seconds = std::clamp<uint32_t>(seconds, 1U, 6U); // or a count might overflow
  PRINTF("profiling for %u s\r\n", (unsigned)seconds);
  std::memset(g_profile, 0, sizeof(g_profile));
  g_profileOther = 0;
  g_profileInterrupts = 0;
  g_profileSamples = 0;
  g_profiling = true;
  setPitRate(PROFILE_HZ);
  for (uint32_t i = 0; i < seconds * 10U; ++i) {
    vTaskDelay(pdMS_TO_TICKS(100));
    alive();
  }
  g_profiling = false;
  setPitRate(g_watchedCount != 0 ? PROFILE_HZ : 1U);

  PRINTF("PROFILE samples %u interrupts %u elsewhere %u\r\n", (unsigned)g_profileSamples, (unsigned)g_profileInterrupts,
         (unsigned)g_profileOther);
  for (uint32_t i = 0; i < LINES * PER_LINE; ++i) {
    uint16_t* pBusiest = std::max_element(g_profile, g_profile + BUCKETS);
    if (*pBusiest == 0) {
      break;
    }
    PRINTF("%s%x:%u", (i % PER_LINE == 0) ? "P " : " ",
           (unsigned)addressOf(static_cast<uint32_t>(pBusiest - g_profile)), (unsigned)*pBusiest);
    if (i % PER_LINE == PER_LINE - 1U) {
      PRINTF("\r\n");
    }
    *pBusiest = 0;
    alive();
  }
  PRINTF("\r\nPROFILE end\r\n");
}

void
watchConstant(const volatile uint32_t* pWords, uint32_t count)
{
  count = std::min(count, MAX_WATCHED);
  g_watchedCount = 0;
  g_pWatched = pWords;
  for (uint32_t i = 0; i < count; ++i) {
    g_watchedValues[i] = pWords[i];
  }
  g_watchedCount = count;
  setPitRate(PROFILE_HZ);
}

} // namespace teensy41::diagnostics
