#pragma once
#include "ConfigBase.h"
#include <cstdint>

#define SHORT_STRING_LENGTH_INCL_0 8
#define LONG_STRING_LENGTH_INCL_0 16

namespace Config::Audio
{
  static constexpr auto type = "audio";

  using ShortString = String<SHORT_STRING_LENGTH_INCL_0>;
  using LongString = String<LONG_STRING_LENGTH_INCL_0>;

  struct Fields : Alternative
  {
    bool isInput = false;
    bool isIq = false;
    ShortString soundApi; // "alsa", "pulse", "jack", "oss", "dummy"
    LongString searchExpression;
    uint32_t sampleRate = 0;
    uint32_t channelCount = 0;
    ShortString format; // "sint8", "sint16", "sint24", "sint32", "float32", "float64"
  };

}

// using AudioConfig = Config::Audio::Fields;
