#pragma once

#include "ConfigBase.h"
#include "GpioLinesConfig.h"
#include "FieldDescriptorConfig.h"

namespace Config::DigitalOutput
{
  static constexpr auto type = "digitaloutput";

  struct Fields : GpioLines::Fields, Alternative
  {
    Optional<FieldPathString> settingPath;
    Optional<Config::FieldDescriptor::Fields> settingDescriptor;
  };
}

// using DigitalOutputConfig = Config::DigitalOutput::Fields;
