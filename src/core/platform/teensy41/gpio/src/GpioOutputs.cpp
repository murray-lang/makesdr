#include <gpio/output/GpioLineWriter.h>

// No digital outputs yet. The shared GPIO layer needs these functions all the same.

ResultCode
gpioWriteLine(GpioLineMask, const GpioLineValue&)
{
  return ResultCode::ERR_GPIO_OUTPUT_LINE_NOT_AVAILABLE;
}

bool
isGpioOutputLineAvailable(GpioLineMask)
{
  return false;
}
