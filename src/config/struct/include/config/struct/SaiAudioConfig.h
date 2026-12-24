#pragma once
#include "ConfigBase.h"
#include <cstdint>

// The board's codec on an SAI:
//  - STM32H745I-DISCO: the on-board WM8994 on SAI2, half duplex, 48 kHz.
//  - Teensy 4.1: an audio shield (SGTL5000), 24 kHz.
// The sample rate isn't configurable: it is fixed by the SAI class.
namespace Config::SaiAudio
{
  static constexpr auto type = "saiaudio";

  struct Fields : Alternative
  {
    // Teensy 4.1 only: 2 = the wired speaker/mic shield (I2C 0x2A); 1 = the shield plugged onto
    // the Teensy (I2C 0x0A), if it isn't needed for I/Q.
    uint32_t sai = 2;
    // uint32_t outputVolume = 70; // Headphone/line-out, 0..100
    // uint32_t inputVolume = 75;  // Line-in (mic via external amp), 0..100. About 75-80 avoids clipping.
  };
}
