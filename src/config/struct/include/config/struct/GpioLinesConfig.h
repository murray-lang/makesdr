#pragma once
#include <cstdint>
#include "ConfigBase.h"

#define MAX_STRING_LENGTH_INCL_0 10

namespace Config::GpioLines
{
  using ConfigString = String<MAX_STRING_LENGTH_INCL_0>;
  using LinesVector = Vector<uint32_t, MAX_GPIO_LINES_PER_DEVICE>;
  struct Fields
  {
    LinesVector lines{};
    ConfigString direction{}; // "input" or "output"
    ConfigString bias{}; //"none", "pull-up" or "pull-down"
    ConfigString edge{}; //"rising", "falling" or "both"
  };
}

// using GpioLinesConfig = Config::GpioLines::Fields;

