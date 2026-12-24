#pragma once


#include "OscillatorStage.h"

class OscillatorMixer : public OscillatorStage
{
public:
  OscillatorMixer() : OscillatorStage() {}
  OscillatorMixer(uint32_t sampleRate, int32_t frequency) : OscillatorStage(sampleRate, frequency) {}
  ~OscillatorMixer() override = default;

  uint32_t processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength) override
  {
      if (m_oscillator.getFrequency() == 0) {
          buffers.flip(); // Zero frequency means no heterodyne. Just return the original signal.
      } else {
          const ComplexSamplesBuffer& input = buffers.input();
          ComplexSamplesBuffer& output = buffers.output();
          m_oscillator.mix(input.data(), output.data(), inputLength);
      }
    return inputLength;
  }
};
