#pragma once
#include "AudioBase.h"
#include <samples/SampleTypes.h>
#include <settings/model/radio/AfSettings.h>

class AudioOutputBase : public AudioBase
{
public:
  AudioOutputBase(const Format& format) : AudioBase(format) {}
  virtual uint32_t addAudioData(const RealSamplesRef& data, uint32_t length, uint32_t numChannels) = 0;
  virtual ResultCode applyAfSettings(const AfSettings& afSettings) = 0;
};