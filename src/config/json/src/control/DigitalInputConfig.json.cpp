#include "config/json/DigitalInputConfig.json.h"
#include "config/json/GpioInputLinesConfig.json.h"

#include <cstring>

namespace Config::DigitalInput
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.type = type;

    ResultCode result =
      Config::GpioInputLines::fromJson(json, reinterpret_cast<Config::GpioInputLines::Fields&>(fields));
    if (result != ResultCode::OK) return result;

    if (json["relatedEncoderIndex"].is<int>()) {
      fields.relatedEncoderIndex = static_cast<int8_t>(json["relatedEncoderIndex"].as<int>());
    }

    if (json["meaning"].is<const char*>()) {
      const char* meaning = json["meaning"].as<const char*>();
      if (strcmp(meaning, "value") == 0) {
        fields.meaning = Meaning::VALUE;
      } else if (strcmp(meaning, "delta") == 0) {
        fields.meaning = Meaning::DELTA;
      } else {
        return ResultCode::ERR_CONFIG_UNKNOWN_TYPE;
      }
    }
    return ResultCode::OK;
  }
}
