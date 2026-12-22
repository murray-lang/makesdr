#include "config/json/BandSelectorConfig.json.h"
#include "config/json/DigitalOutputConfig.json.h"
#include "config/json/BandSelectorBandsConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::BandSelector
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    ResultCode result = DigitalOutput::fromJson(json, fields);
    fields.type = type; // Override what was set above
    if (result != ResultCode::OK) return result;

    Json::Reader in(json);
    in.required("defaultOut", fields.defaultOut, ResultCode::ERR_CONFIG_BAND_SELECTOR_MISSING_DEFAULT_OUT);
    in.required("bands", fields.bands, ResultCode::ERR_CONFIG_BAND_SELECTOR_MISSING_BANDS);
    if (in.ok() && fields.bands.empty()) return ResultCode::ERR_CONFIG_BAND_SELECTOR_MISSING_BANDS;
    return in.result();
  }
}
