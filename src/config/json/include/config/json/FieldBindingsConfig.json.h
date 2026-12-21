#pragma once
#include "ConfigBase.json.h"
#include <config/struct/FieldBindingsConfig.h>

namespace Config::FieldBindings
{
  /**
   * Parses an array of contexts, each an array of bindings:
   *   [ [ { "path": "...", "altPath": "..." }, ... ], ... ]          (dotted string paths)
   *   [ [ { "descriptor": {...}, "altDescriptor": {...} }, ... ], ... ] (tag descriptors)
   * All keys are optional; a missing one means "no target".
   */
  extern ResultCode fromJson(const JsonVariantConst& json, Contexts& contexts);
}
