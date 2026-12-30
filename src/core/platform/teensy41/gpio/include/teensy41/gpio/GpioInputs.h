#pragma once

#include <gpio/base/GpioLineMask.h>

/*
 * The digital inputs. A line's number, in the radio's configuration and in line masks, is its
 * Teensy pin number, so only pins 0 to 31 can be used. See GpioInputs.cpp for which are inputs.
 * They have pull-ups: connect switches and encoders between them and ground (activeHigh false).
 *
 * gpioReadLine() and isGpioInputLineAvailable() are declared in <gpio/input/GpioLineReader.h>.
 */

/**
 * Sets up the pins and starts their interrupts, on both edges. Call it once whatever handles
 * them has started, i.e. after the radio.
 */
void gpioInputsStart();

/**
 * Called in an interrupt for each edge. The application defines it, as it does
 * HAL_GPIO_EXTI_Callback() on the STM32, and passes it on to Gpio::handlePinTransition().
 */
void gpioInputCallback(GpioLineMask line);
