#include "config/json/AudioSignalIqSourceConfig.json.h"
#include "config/json/AudioIqSourceConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::AudioSignalIqSource
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    ResultCode result = AudioIqSource::fromJson(json, fields);
    fields.type = type; // Override what was set above
    if (result != ResultCode::OK) return result;

    Json::Reader in(json);
    in.optional("reverse", fields.reverse, false);
    return in.result();
  }
}
