#include <algorithm>
#include "config/json/AudioConfig.json.h"
#include "config/json/JsonReader.h"

namespace Config::Audio
{
  namespace Key
  {
    constexpr auto soundApi = "soundApi";
    constexpr auto isInput = "isInput";
    constexpr auto isIq = "isIq";
    constexpr auto searchExpression = "searchExpression";
    constexpr auto sampleRate = "sampleRate";
    constexpr auto channelCount = "channelCount";
    constexpr auto format = "format";
  }

  ResultCode fromJson(const JsonVariantConst& json, Fields& fields)
  {
    fields.type = type;
    Json::Reader in(json);
    in.required(Key::soundApi, fields.soundApi, ResultCode::ERR_CONFIG_AUDIO_MISSING_API);
    in.required(Key::isInput, fields.isInput, ResultCode::ERR_CONFIG_AUDIO_MISSING_IS_INPUT);
    in.required(Key::isIq, fields.isIq, ResultCode::ERR_CONFIG_AUDIO_MISSING_IS_IQ);
    in.required(Key::searchExpression, fields.searchExpression, ResultCode::ERR_CONFIG_AUDIO_MISSING_SEARCH_EXPRESSION);
    in.required(Key::sampleRate, fields.sampleRate, ResultCode::ERR_CONFIG_AUDIO_MISSING_SAMPLE_RATE);
    in.required(Key::channelCount, fields.channelCount, ResultCode::ERR_CONFIG_AUDIO_MISSING_CHANNELS);
    in.required(Key::format, fields.format, ResultCode::ERR_CONFIG_AUDIO_MISSING_FORMAT);
    fields.channelCount = std::min<uint32_t>(fields.channelCount, 2);
    return in.result();
  }

  void toJson(const Fields& fields, JsonObject& json)
  {
    json["type"] = type;
    json[Key::isInput] = fields.isInput;
    json[Key::isIq] = fields.isIq;
    json[Key::soundApi] = fields.soundApi;
    json[Key::searchExpression] = fields.searchExpression;
    json[Key::sampleRate] = fields.sampleRate;
    json[Key::channelCount] = fields.channelCount;
    json[Key::format] = fields.format;
  }
}
