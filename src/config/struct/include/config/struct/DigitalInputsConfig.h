#pragma once

#include "ConfigBase.h"

#include "DigitalInputConfig.h"
#include "FieldBindingsConfig.h"
#include "CrossPlatformTypes.h"


namespace Config::DigitalInputs
{
  static constexpr auto type = "digitalinputs";

  using DigitalInputConfigVector = Vector<DigitalInput::Fields, MAX_DIGITAL_INPUT_HANDLERS>;

  struct Fields : Alternative
  {
    // contexts[c][i] binds inputs[i] while context c is active.
    FieldBindings::Contexts contexts;
    DigitalInputConfigVector inputs;
  };

}
