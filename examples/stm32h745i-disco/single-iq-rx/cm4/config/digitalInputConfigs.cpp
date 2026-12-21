#include "digitalInputConfigs.h"

Config::DigitalInput::Fields rotaryEncoder1Config = {
  Config::GpioInputLines::Fields{
    Config::GpioLines::Fields{
      { 4, 8 }, // lines
      "input",  // direction
      "none",   // bias
      "both",   // edge
    },
    false, // debounce
    true,  // activeHigh
    true   // rotaryEncoder
  },
  Config::Alternative{ Config::DigitalInput::type }
};

Config::DigitalInput::Fields rotaryEncoder2Config = {
  Config::GpioInputLines::Fields{
    Config::GpioLines::Fields{
      { 1, 3 }, // lines
      "input",  // direction
      "none",   // bias
      "both",   // edge
    },
    false, // debounce
    true,  // activeHigh
    true   // rotaryEncoder
  },
  Config::Alternative{ Config::DigitalInput::type }
};

// Base order matters: DigitalInput::Fields : GpioInputLines::Fields, Alternative
Config::DigitalInput::Fields digitalInputConfig = {
  Config::GpioInputLines::Fields{
    Config::GpioLines::Fields{
      { 13 },   // lines
      "input",  // direction
      "none",   // bias
      "both",   // edge
    },
    true, // debounce
    true,  // activeHigh
    false // rotaryEncoder

  },

  Config::Alternative{ Config::DigitalInput::type },
  0 // relatedEncoderIndex
};

// Aggregates with base classes can't use designated initialisers, so it's all positional.
Config::DigitalInputs::Fields digitalInputsConfig = {
  Config::Alternative{ Config::DigitalInputs::type },
  { // contexts: contexts[c][i] binds inputs[i] in context c. { path, altPath }; "" = no target
    {
      {
        "active_bands.focus_band.focus_pipeline.base.rf.frequency",
        "active_bands.focus_band.rf.frequency"
      },
      {
        "active_bands.focus_band.focus_pipeline.base.iq_corrections.amplitude",
        "active_bands.focus_band.focus_pipeline.base.iq_corrections.phase"
      }
    },
    {}
  },
  {
    rotaryEncoder1Config,
    rotaryEncoder2Config,
    digitalInputConfig
  } // inputs
};
