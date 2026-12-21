#pragma once

#include "ConfigBase.h"

#include "DigitalInputConfig.h"
#include "FieldBindingsConfig.h"
#include "CrossPlatformTypes.h"


namespace Config::DigitalInputs
{
  static constexpr auto type = "digitalinputs";

#ifdef USE_ETL
  using DigitalInputConfigVector  = etl::vector<DigitalInput::Fields, MAX_DIGITAL_INPUT_HANDLERS>;
#else
  using DigitalInputConfigVector  = std::vector<DigitalInput::Fields>;
#endif

  struct Fields : Alternative
  {
    // contexts[c][i] binds inputs[i] while context c is active.
    FieldBindings::Contexts contexts;
    DigitalInputConfigVector inputs;
  };

}
