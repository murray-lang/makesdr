#include "config/json/CapabilitiesConfig.json.h"

#include "config/json/FrequencyRangeConfig.json.h"
#include "config/json/TxCapabilitiesConfig.json.h"
#include "config/json/IqCapabilitiesConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::Capabilities
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    Json::Reader in(json);
    in.optional("rx", fields.rx, true);
    in.optional("tx", fields.tx);
    in.optional("iq", fields.iq);
    in.required("frequencyRanges", fields.frequencyRanges, ResultCode::ERR_CONFIG_CAPABILITIES_MISSING_FREQUENCY_RANGE);
    return in.result();
  }
}
