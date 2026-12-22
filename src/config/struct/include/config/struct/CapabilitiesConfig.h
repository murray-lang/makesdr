#pragma once

#include "ConfigBase.h"
#include "TxCapabilitiesConfig.h"
#include "IqCapabilitiesConfig.h"
#include "FrequencyRangeConfig.h"

using FrequencyRangeConfigVector = Config::Vector<Config::FrequencyRange::Fields, MAX_FREQUENCY_RANGES>;

namespace Config::Capabilities
{
  static constexpr auto type = "capabilities";
  struct Fields
  {
    bool rx{true};
    Optional<TxCapabilities::Fields> tx;
    Optional<IqCapabilities::Fields> iq;
    FrequencyRangeConfigVector frequencyRanges;
  };
};