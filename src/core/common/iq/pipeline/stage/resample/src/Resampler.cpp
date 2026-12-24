#include "iq/resample/Resampler.h"

#include <algorithm>
#include <cmath>

Resampler::Resampler()
  : m_interpolation(1)
#ifdef IS_LINUX
  , m_rational(nullptr)
  , m_maxBurst(0)
#endif
{
}

Resampler::~Resampler()
{
  clear();
}

void
Resampler::clear()
{
  m_pDecimator.reset();
  m_pInterpolator.reset();
  m_interpolation = 1;
#ifdef IS_LINUX
  if (m_rational != nullptr) {
    resamp_crcf_destroy(m_rational);
    m_rational = nullptr;
  }
#endif
}

uint32_t
Resampler::configure(uint32_t inputSampleRate, uint32_t outputSampleRate)
{
  clear();
  if (inputSampleRate == 0 || outputSampleRate == 0 || inputSampleRate == outputSampleRate) {
    return inputSampleRate;
  }
  const bool down = outputSampleRate < inputSampleRate;
  const uint32_t higher = std::max(inputSampleRate, outputSampleRate);
  const uint32_t lower = std::min(inputSampleRate, outputSampleRate);
  const uint32_t ratio = std::min((higher + lower / 2U) / lower, RateFilter::MAX_RATIO);

#ifdef IS_LINUX
  if (ratio * lower != higher) {
    createRational(inputSampleRate, outputSampleRate);
    return outputSampleRate;
  }
#endif
  if (ratio == 1) {
    return inputSampleRate; // nearest
  }
  if (down) {
    m_pDecimator.reset(new Decimator(ratio));
    return inputSampleRate / ratio;
  }
  m_pInterpolator.reset(new Interpolator(ratio));
  m_interpolation = ratio;
  return inputSampleRate * ratio;
}

uint32_t
Resampler::processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength)
{
  const ComplexSamplesBuffer& in = buffers.input();
  ComplexSamplesBuffer& out = buffers.output();
  if (m_pDecimator) {
    return m_pDecimator->process(in.data(), out.data(), inputLength);
  }
  if (m_pInterpolator) {
    return m_pInterpolator->process(in.data(), out.data(),
                                    std::min<uint32_t>(inputLength, out.size() / m_interpolation));
  }
#ifdef IS_LINUX
  if (m_rational != nullptr) {
    return processRational(in, out, inputLength);
  }
#endif
  buffers.flip(); // The pipeline flips again, leaving the input in place.
  return inputLength;
}

#ifdef IS_LINUX
void
Resampler::createRational(uint32_t inputSampleRate, uint32_t outputSampleRate)
{
  const float ratio = static_cast<float>(outputSampleRate) / static_cast<float>(inputSampleRate);
  const float narrowing = std::min(1.0f, ratio); // of the band, relative to the input's

  // The length is in input samples, so has to grow with the decimation to be as sharp, while
  // the filters in the bank (fractional delays) can be as much fewer.
  const auto decimation = static_cast<unsigned int>(std::max(1L, std::lround(1.0f / ratio)));
  const unsigned int semiLength = RateFilter::TAPS_PER_RATIO / 2U * decimation;
  const unsigned int filters = std::max(4U, 32U / decimation);
  m_rational = resamp_crcf_create(ratio, semiLength, 5.0f / 12.0f * narrowing, 100.0f, filters);
  // The most samples that one input can produce
  m_maxBurst = static_cast<uint32_t>(std::ceil(ratio)) + 1U;
}

uint32_t
Resampler::processRational(const ComplexSamplesBuffer& in, ComplexSamplesBuffer& out, uint32_t inputLength)
{
  const uint32_t capacity = out.size();
  uint32_t outputLength = 0;
  for (uint32_t i = 0; i < inputLength && outputLength + m_maxBurst <= capacity; ++i) {
    unsigned int count = 0;
    // liquid's float complex is binary compatible with std::complex<float>
    resamp_crcf_execute(m_rational, in[i], &out[outputLength], &count);
    outputLength += count;
  }
  return outputLength;
}
#endif
