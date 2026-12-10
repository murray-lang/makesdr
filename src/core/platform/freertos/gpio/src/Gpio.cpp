#include "gpio/service/Gpio.h"

#ifndef GPIO_TASK_PRIORITY
#define GPIO_TASK_PRIORITY 6
#endif

ResultCode
Gpio::requestInputs(const char * contextId, GpioInputLinesRequestVector& requests)
{
  return m_inputLinesSource.requestLines(contextId, requests);
}

ResultCode
Gpio::requestOutputs(const char * contextId, GpioOutputLinesRequest* requests)
{
  return m_outputLinesSource.requestLines(contextId, requests);
}

ResultCode Gpio::startInputs()
{
  return m_inputLinesSource.start(configMINIMAL_STACK_SIZE*8, GPIO_TASK_PRIORITY, "gpio"); //TODO: create a CMake option for priority
}

void
Gpio::stopInputs()
{
  m_inputLinesSource.stop();
}