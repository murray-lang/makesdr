#include "teensy41/display/ResistiveTouch.h"

#include <algorithm>
#include <cstdlib>

#include "board.h"
#include "fsl_adc.h"
#include "fsl_gpio.h"
#include "fsl_iomuxc.h"
#include "pin_mux.h"

namespace teensy41::display {

namespace {

struct Pin
{
  GPIO_Type* gpio;
  uint32_t pin;
};

// As in BOARD_InitTouchPins()
const Pin X_PLUS = { GPIO4, 6 };
const Pin X_MINUS = { GPIO1, 22 };
const Pin Y_PLUS = { GPIO1, 23 };
const Pin Y_MINUS = { GPIO4, 8 };
constexpr uint32_t X_MINUS_CHANNEL = 11;
constexpr uint32_t Y_PLUS_CHANNEL = 12;

constexpr uint32_t SETTLE_US = 20;          // the sheets have some capacitance
constexpr uint32_t MAX_CONVERSIONS = 30;    // about 20 us each
constexpr int32_t STEADY = 6;               // of 4095, about half a pixel
constexpr uint32_t CHARGE_US = 5;
// Untouched reads under 150, and a firm touch over 3800
constexpr uint16_t PRESSED = 1500;          // a contact of about 40 kohm, against the 22k pull-up
constexpr uint16_t STILL_PRESSED = 700;     // and of about 100 kohm
constexpr uint32_t PAD_ANALOG = 0x00B0U;    // as in BOARD_InitTouchPins()
constexpr uint32_t PAD_PULL_UP = 0xF0B0U;   // the same with PUS=11 (22k up), PUE=1, PKE=1

void
drive(const Pin& pin, uint8_t level)
{
  GPIO_PinWrite(pin.gpio, pin.pin, level);
  pin.gpio->GDIR |= 1UL << pin.pin;
}

void
release(const Pin& pin)
{
  pin.gpio->GDIR &= ~(1UL << pin.pin);
}

uint16_t
convert(uint32_t channel)
{
  adc_channel_config_t config = {};
  config.channelNumber = channel;
  ADC_SetChannelConfig(ADC1, 0, &config);   // starts it
  while (ADC_GetChannelStatusFlags(ADC1, 0) == 0U) {
  }
  return static_cast<uint16_t>(ADC_GetChannelConversionValue(ADC1, 0));
}

void
settle()
{
  SDK_DelayAtLeastUs(SETTLE_US, SystemCoreClock);
}

/** Waits for as long as the level is still changing: the lighter the touch, the longer it takes. */
uint16_t
convertSettled(uint32_t channel)
{
  settle();
  int32_t previous = convert(channel);
  for (uint32_t i = 0; i < MAX_CONVERSIONS; ++i) {
    const int32_t level = convert(channel);
    if (std::abs(level - previous) <= STEADY) {
      return static_cast<uint16_t>(level);
    }
    previous = level;
  }
  return static_cast<uint16_t>(previous);
}

} // namespace

bool
ResistiveTouch::start()
{
  for (const Pin* pPin : { &X_PLUS, &X_MINUS, &Y_PLUS, &Y_MINUS }) {
    const gpio_pin_config_t input = { kGPIO_DigitalInput, 0, kGPIO_NoIntmode };
    GPIO_PinInit(pPin->gpio, pPin->pin, &input);
  }
  BOARD_InitTouchPins();

  adc_config_t config;
  ADC_GetDefaultConfig(&config);
  config.resolution = kADC_Resolution12Bit;
  config.clockSource = kADC_ClockSourceIPG;       // 150 MHz
  config.clockDriver = kADC_ClockDriver8;         // to 18.75 MHz (the limit is 20)
  config.enableLongSample = true;                 // the sheets are hundreds of ohms
  config.samplePeriodMode = kADC_SamplePeriodLong24Clcoks;
  ADC_Init(ADC1, &config);
  ADC_SetHardwareAverageConfig(ADC1, kADC_HardwareAverageCount8);
  return ADC_DoAutoCalibration(ADC1) == kStatus_Success;
}

/**
 * With the Y sheet at 0 V and a pull-up on the X sheet, that stays high unless they touch, and is
 * lower the better the contact: the sheets' own resistance hardly matters next to the pull-up's,
 * so it is the same all over the panel. The X sheet is charged first, as the pull-up is slow to.
 */
uint16_t
ResistiveTouch::measurePressure()
{
  release(Y_PLUS);
  release(Y_MINUS);
  drive(X_PLUS, 1);
  drive(X_MINUS, 1);
  SDK_DelayAtLeastUs(CHARGE_US, SystemCoreClock);
  IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_06_GPIO1_IO22, PAD_PULL_UP);
  release(X_PLUS);
  release(X_MINUS);
  drive(Y_PLUS, 0);
  drive(Y_MINUS, 0);
  settle();
  const uint16_t level = convert(X_MINUS_CHANNEL);
  IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_06_GPIO1_IO22, PAD_ANALOG);
  m_lastPressure = static_cast<uint16_t>(4095U - std::min<uint16_t>(level, 4095U));
  return m_lastPressure;
}

uint16_t
ResistiveTouch::measureX()
{
  release(Y_PLUS);
  release(Y_MINUS);
  drive(X_PLUS, 1);
  drive(X_MINUS, 0);
  return convertSettled(Y_PLUS_CHANNEL);
}

uint16_t
ResistiveTouch::measureY()
{
  release(X_PLUS);
  release(X_MINUS);
  drive(Y_PLUS, 1);
  drive(Y_MINUS, 0);
  return convertSettled(X_MINUS_CHANNEL);
}

bool
ResistiveTouch::read(Reading& reading, bool held)
{
  const uint16_t threshold = held ? STILL_PRESSED : PRESSED;
  if (measurePressure() < threshold) {
    return false;
  }
  const uint16_t x = measureX();
  const uint16_t y = measureY();
  // If it was lifted meanwhile, the position is meaningless
  const uint16_t pressure = measurePressure();
  if (pressure < threshold) {
    return false;
  }
  reading = { x, y, pressure };
  return true;
}

} // namespace teensy41::display
