#pragma once

#include "DigitalOutputConfig.h"
#include "BandSelectorBandsConfig.h"


#define MAX_BAND_SELECTOR_BANDS 13

namespace Config::BandSelector
{
  static constexpr auto type = "bandselector";

  using OptionalBandConfig = Optional<Band::Fields>;
  using BandsVector = Vector<OptionalBandConfig, MAX_BAND_SELECTOR_BANDS>;

  struct Fields : DigitalOutput::Fields
  {
    uint32_t defaultOut{};
    BandsVector bands;
  };
}

// using BandSelectorConfig = Config::BandSelector::Fields;
