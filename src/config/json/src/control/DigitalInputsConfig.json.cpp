#include "config/json/DigitalInputsConfig.json.h"
#include "config/json/DigitalInputConfig.json.h"
#include "config/json/FieldBindingsConfig.json.h"

namespace Config::DigitalInputs
{
  ResultCode fromJson(const TypedJson& json, Config::DigitalInputs::Fields& fields)
  {
    fields.type = type;
    fields.contexts.clear();
    fields.inputs.clear();

    if (json.config["contexts"].is<JsonArrayConst>()) {
      ResultCode result = FieldBindings::fromJson(json.config["contexts"], fields.contexts);
      if (result != ResultCode::OK) return result;
    }
    if (JsonArrayConst inputs = json.config["inputs"]) {
      for (JsonVariantConst inputJson : inputs) {
        DigitalInput::Fields diFields{};
        ResultCode result = DigitalInput::fromJson(inputJson, diFields);
        if (result != ResultCode::OK) return result;

        fields.inputs.emplace_back(diFields);
      }
    }
    return ResultCode::OK;
  }
}
