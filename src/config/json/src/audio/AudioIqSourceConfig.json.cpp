#include "config/json/AudioIqSourceConfig.json.h"
#include "config/json/AudioConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::AudioIqSource
{
  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.type = type;
    Json::Reader in(json);
    in.required("audioInput", fields.audioInput, ResultCode::ERR_CONFIG_IQ_AUDIO_INPUT_MISSING);
    return in.result();
  }
}
