//
// Created by murray on 15/9/25.
//

#pragma once

#include "ConfigBase.h"
#include "CrossPlatformTypes.h"

#include "DigitalOutputConfig.h"
#include "BandSelectorConfig.h"

namespace Config::DigitalOutputs
{
  static constexpr auto type = "digitaloutputs";

  using DigitalOutputConfigVariant = variant<DigitalOutput::Fields, BandSelector::Fields>;

  using DigitalOutputConfigVector = Vector<DigitalOutputConfigVariant, MAX_DIGITAL_OUTPUT_HANDLERS>;

  struct Fields : Alternative
  {
    DigitalOutputConfigVector outputs;
  };
}
