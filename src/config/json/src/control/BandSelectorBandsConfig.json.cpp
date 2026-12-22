#include "config/json/BandSelectorBandsConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::BandSelector::Band
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    Json::Reader in(json);
    in.required("fromFrequency", fields.fromFrequency, ResultCode::ERR_CONFIG_BAND_MISSING_FROM_FREQUENCY);
    in.required("toFrequency", fields.toFrequency, ResultCode::ERR_CONFIG_BAND_MISSING_TO_FREQUENCY);
    in.required("outValue", fields.outValue, ResultCode::ERR_CONFIG_BAND_MISSING_OUT_VALUE);
    return in.result();
  }
}
