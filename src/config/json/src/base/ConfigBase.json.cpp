#include "config/json/ConfigBase.json.h"
#include "config/json/JsonReader.h"

namespace Config
{
  ResultCode fromJson(const JsonVariantConst& json, Alternative& fields)
  {
    Json::Reader in(json);
    in.required("type", fields.type, ResultCode::ERR_CONFIG_MISSING_TYPE);
    return in.result();
  }
}
