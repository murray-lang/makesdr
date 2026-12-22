#include "config/json/AdcIqSourceConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::AdcIqSource
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.type = type;
    Json::Reader in(json);
    in.required("sampleRate", fields.sampleRate, ResultCode::ERR_CONFIG_ADC_MISSING_SAMPLE_RATE);
    return in.result();
  }
}
