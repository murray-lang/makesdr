#include "config/json/IqIoConfig.json.h"
#include "config/json/TypedJson.h"
#include "config/json/JsonReader.h"
#include "config/json/AudioConfig.json.h"
#include "config/json/AudioIqSourceConfig.json.h"
#include "config/json/AudioSignalIqSourceConfig.json.h"
#include "config/json/SaiAudioConfig.json.h"
#include <CrossPlatformTypes.h>

namespace Config::IqIo
{
  static ResultCode sourceFactory(const TypedJson& json, IqSourceConfigVariant& sourceVariant)
  {
    ResultCode result = ResultCode::OK;
    if (json.type == AudioSignalIqSource::type) {
      AudioSignalIqSource::Fields fields{};
      result = AudioSignalIqSource::fromJson(json.config, fields);
      if (result == ResultCode::OK) {
        sourceVariant.emplace<AudioSignalIqSource::Fields>(fields);
      }
      return result;
    }
    if (json.type == AudioIqSource::type) {
        AudioIqSource::Fields fields{};
      result = AudioIqSource::fromJson(json.config, fields);
      if (result == ResultCode::OK) {
        sourceVariant.emplace<AudioIqSource::Fields>(fields);
      }
      return result;
    }
    return ResultCode::ERR_CONFIG_UNKNOWN_TYPE;
  }

  static ResultCode outputFactory(const TypedJson& json, AudioOutputConfigVariant& outputVariant)
  {
    ResultCode result = ResultCode::OK;
    if (json.type == Audio::type) {
      Audio::Fields fields{};
      result = Audio::fromJson(json.config, fields);
      if (result == ResultCode::OK) {
        outputVariant.emplace<Audio::Fields>(fields);
      }
      return result;
    }
    if (json.type == SaiAudio::type) {
      SaiAudio::Fields fields{};
      result = SaiAudio::fromJson(json.config, fields);
      if (result == ResultCode::OK) {
        outputVariant.emplace<SaiAudio::Fields>(fields);
      }
      return result;
    }
    return ResultCode::ERR_CONFIG_UNKNOWN_TYPE;
  }

  ResultCode fromJson(JsonVariantConst json, Fields& fields)
  {
    const JsonVariantConst iqSource = json["iqSource"];
    if (!Json::present(iqSource)) return ResultCode::ERR_CONFIG_MISSING_IQ_SOURCE;
    const JsonVariantConst audioOutput = json["audioOutput"];
    if (!Json::present(audioOutput)) return ResultCode::ERR_CONFIG_MISSING_AUDIO_OUTPUT;

    TypedJson taggedSourceJson;
    ResultCode result = taggedSourceJson.fromJson(iqSource);
    if (result != ResultCode::OK) return result;

    result = sourceFactory(taggedSourceJson, fields.iqSource);
    if (result != ResultCode::OK) return result;

    TypedJson taggedOutputJson;
    result = taggedOutputJson.fromJson(audioOutput);
    if (result != ResultCode::OK) return result;

    return outputFactory(taggedOutputJson, fields.audioOutput);
  }
}