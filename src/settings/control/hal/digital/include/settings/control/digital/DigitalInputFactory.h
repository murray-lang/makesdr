#pragma once

#include "DigitalInput.h"
#include "config/struct/DigitalInputsConfig.h"
#include "settings/model/update/ResolveDottedStringFunc.h"

class DigitalInputFactory
{
public:
  static ResultCode create(
    const Config::DigitalInput::Fields& config,
    DigitalInput& input,
    ResolveDottedStringFunc resolver);
};
