#pragma once
#include "ConfigBase.h"

// I/Q from the board's own ADCs:
//  - STM32H745I-DISCO: the MCU's.
//  - Teensy 4.1: the line input of the audio shield plugged onto it, 96 kHz (or 48 kHz).
namespace Config::AdcIqSource
{
  static constexpr auto type = "adciqsource";

  struct Fields : Alternative
  {
    uint32_t sampleRate = 0;
    bool reverse = false; // swap I and Q (Teensy 4.1 only)
  };
}
