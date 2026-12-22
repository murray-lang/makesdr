#include "config/json/IqCapabilitiesConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::IqCapabilities
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    Json::Reader in(json);
    in.optional("dualPipeline", fields.dualPipeline, false);
    return in.result();
  }
}
