#include "config/json/FrequencyRangeConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::FrequencyRange
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    Json::Reader in(json);
    in.optional("min", fields.min, 0);
    in.optional("max", fields.max, 0);
    return in.result();
  }
}
