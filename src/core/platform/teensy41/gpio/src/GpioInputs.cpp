#include "teensy41/gpio/GpioInputs.h"

#include <gpio/input/GpioLineReader.h>

#include "board.h"
#include "pin_mux.h"

namespace
{
  // May call FreeRTOS. After the audio's, the display's and USB's.
  constexpr uint32_t IRQ_PRIORITY = 8;

  struct InputPin
  {
    uint8_t line;   // Teensy pin number
    GPIO_Type* pPort;
    uint8_t bit;
  };

  // Keep in step with BOARD_InitDigitalInputPins(). They are all in the upper halves of ports 1,
  // 3 and 4: a pin elsewhere needs another interrupt handler below.
  const InputPin PINS[] = {
    { 26, GPIO1, 30 },
    { 27, GPIO1, 31 },
    { 28, GPIO3, 18 },
    { 29, GPIO4, 31 },
    { 30, GPIO3, 23 },
    { 31, GPIO3, 22 },
  };
  constexpr IRQn_Type IRQS[] = {
    GPIO1_Combined_16_31_IRQn, GPIO3_Combined_16_31_IRQn, GPIO4_Combined_16_31_IRQn
  };

  const InputPin*
  findPin(GpioLineMask mask)
  {
    for (const InputPin& pin : PINS) {
      if (mask == (GpioLineMask{1} << pin.line)) {
        return &pin;
      }
    }
    return nullptr;
  }

  void
  handleInterrupt(GPIO_Type* pPort)
  {
    const uint32_t flags = GPIO_PortGetInterruptFlags(pPort) & pPort->IMR;
    // Cleared first, so that an edge from here on interrupts again
    GPIO_PortClearInterruptFlags(pPort, flags);
    for (const InputPin& pin : PINS) {
      if (pin.pPort == pPort && (flags & (1UL << pin.bit)) != 0U) {
        gpioInputCallback(GpioLineMask{1} << pin.line);
      }
    }
    SDK_ISR_EXIT_BARRIER;
  }
}

ResultCode
gpioReadLine(GpioLineMask mask, GpioLineValue* result)
{
  const InputPin* pPin = findPin(mask);
  if (pPin == nullptr) return ResultCode::ERR_GPIO_INPUT_LINE_NOT_AVAILABLE;

  *result = static_cast<GpioLineValue>(GPIO_PinRead(pPin->pPort, pPin->bit));
  return ResultCode::OK;
}

bool
isGpioInputLineAvailable(GpioLineMask mask)
{
  return findPin(mask) != nullptr;
}

void
gpioInputsStart()
{
  BOARD_InitDigitalInputPins();
  SDK_DelayAtLeastUs(10, SystemCoreClock); // for the pull-ups

  constexpr gpio_pin_config_t CONFIG = { kGPIO_DigitalInput, 0, kGPIO_IntRisingOrFallingEdge };
  for (const InputPin& pin : PINS) {
    GPIO_PinInit(pin.pPort, pin.bit, &CONFIG);
    GPIO_PortClearInterruptFlags(pin.pPort, 1UL << pin.bit);
    GPIO_PortEnableInterrupts(pin.pPort, 1UL << pin.bit);
  }
  for (const IRQn_Type irq : IRQS) {
    NVIC_SetPriority(irq, IRQ_PRIORITY);
    NVIC_EnableIRQ(irq);
  }
}

extern "C" {

void GPIO1_Combined_16_31_IRQHandler(void) { handleInterrupt(GPIO1); }
void GPIO3_Combined_16_31_IRQHandler(void) { handleInterrupt(GPIO3); }
void GPIO4_Combined_16_31_IRQHandler(void) { handleInterrupt(GPIO4); }

}
