#include "audio/AudioOutputFactory.h"

ResultCode
AudioOutputFactory::create(const Config::IqIo::AudioOutputConfigVariant& config, AudioOutputVariant& output)
{
  if (holds_alternative<Config::SaiAudio::Fields>(config)) {
    const uint32_t sai = get<Config::SaiAudio::Fields>(config).sai;
    if (sai != 1 && sai != 2) {
      return ResultCode::ERR_AUDIO_OUTPUT_UNKNOWN_TYPE;
    }
    output.emplace<SaiAudioOutput>(sai);
    return ResultCode::OK;
  }
  return ResultCode::ERR_AUDIO_OUTPUT_UNKNOWN_TYPE;
}
