#include "config/json/TxCapabilitiesConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::TxCapabilities
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    Json::Reader in(json);
    in.optional("splitBand", fields.splitBand, false);
    return in.result();
  }
}
