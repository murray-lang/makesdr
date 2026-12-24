#pragma once

#include <CrossPlatformTypes.h>
#include <iq/pipeline/stage/IqPipelineStage.h>
#include <samples/SampleTypes.h>

#include "Decimator.h"
#include "Interpolator.h"

#ifdef IS_LINUX
#include <liquid/liquid.h>
#endif

/**
 * Changes the sample rate by a whole number up to RateFilter::MAX_RATIO, up or down (or not at
 * all). That covers every rate used with a radio's own hardware. On Linux other ratios work too,
 * at greater cost, since a sound card may insist on e.g. 44.1 kHz.
 */
class Resampler : public IqPipelineStage
{
public:
  Resampler();
  ~Resampler() override;

  Resampler(const Resampler&) = delete;
  Resampler& operator=(const Resampler&) = delete;

  /**
   * Returns the output rate that will really be produced: outputSampleRate if possible, else
   * the nearest that is.
   */
  uint32_t configure(uint32_t inputSampleRate, uint32_t outputSampleRate);

  /** Output beyond the buffer's capacity is lost: see PIPELINE_BUFFER_LENGTH. */
  uint32_t processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength) override;

private:
  void clear();

  // Made only when needed: radios whose rates match pay nothing for them
  unique_ptr<Decimator> m_pDecimator;
  unique_ptr<Interpolator> m_pInterpolator;
  uint32_t m_interpolation;

#ifdef IS_LINUX
  void createRational(uint32_t inputSampleRate, uint32_t outputSampleRate);
  uint32_t processRational(const ComplexSamplesBuffer& in, ComplexSamplesBuffer& out, uint32_t inputLength);

  resamp_crcf m_rational;
  uint32_t m_maxBurst;
#endif
};
