#include "config/json/DigitalInputConfig.json.h"
#include "config/json/GpioInputLinesConfig.json.h"
#include "config/json/JsonReader.h"

#include <cstring>

namespace Config::DigitalInput
{
  static ResultCode meaningFromJson(const char* meaning, Optional<Meaning>& out)
  {
    if (strcmp(meaning, "value") == 0) {
      out = Meaning::VALUE;
    } else if (strcmp(meaning, "delta") == 0) {
      out = Meaning::DELTA;
    } else {
      return ResultCode::ERR_CONFIG_UNKNOWN_TYPE;
    }
    return ResultCode::OK;
  }

  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.type = type;

    ResultCode result = GpioInputLines::fromJson(json, fields);
    if (result != ResultCode::OK) return result;

    Json::Reader in(json);
    in.optional("relatedEncoderIndex", fields.relatedEncoderIndex);
    if (!in.ok()) return in.result();

    if (const char* meaning = json["meaning"].as<const char*>()) {
      return meaningFromJson(meaning, fields.meaning);
    }
    return ResultCode::OK;
  }
}
