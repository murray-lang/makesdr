#ifndef TEENSY41_AUDIO_OUTPUT_FACTORY_H
#define TEENSY41_AUDIO_OUTPUT_FACTORY_H

#include "AudioOutputVariant.h"
#include <config/struct/IqIoConfig.h>

class AudioOutputFactory
{
public:
  static ResultCode create(const Config::IqIo::AudioOutputConfigVariant& config, AudioOutputVariant& output);
};

#endif // TEENSY41_AUDIO_OUTPUT_FACTORY_H
