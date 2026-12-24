#include "iq/resample/Interpolator.h"

Interpolator::Interpolator(uint32_t ratio)
  : m_ratio(ratio)
{
  // A sample in every `ratio` of the raised-rate signal is an input and the rest are 0, which
  // costs that factor in level: hence the gain. Each output only needs the taps that meet inputs.
  sdrreal halfTaps[RateFilter::MAX_TAPS / 2];
  RateFilter::design(ratio, static_cast<sdrreal>(ratio), halfTaps);
  const uint32_t taps = ratio * RateFilter::TAPS_PER_RATIO;
  for (uint32_t phase = 0; phase < ratio; ++phase) {
    for (uint32_t i = 0; i < RateFilter::TAPS_PER_RATIO; ++i) {
      const uint32_t tap = phase + ratio * (RateFilter::TAPS_PER_RATIO - 1U - i);
      m_taps[phase][i] = halfTaps[(tap < taps / 2U) ? tap : taps - 1U - tap];
    }
  }
  m_history.reset(RateFilter::TAPS_PER_RATIO);
}

uint32_t
Interpolator::process(const sdrcomplex* pIn, sdrcomplex* pOut, uint32_t inputLength)
{
  static_assert(RateFilter::TAPS_PER_RATIO % 4 == 0, "The loop below is unrolled by 4");

  m_history.append(pIn, inputLength);
  for (uint32_t last = 0; last < inputLength; ++last) {
    const auto* pWindow = reinterpret_cast<const sdrreal*>(m_history.windowEndingAt(pIn, last));
    for (uint32_t phase = 0; phase < m_ratio; ++phase) {
      const sdrreal* pSample = pWindow;
      const sdrreal* pTap = m_taps[phase];
      sdrreal re = 0.0f;
      sdrreal im = 0.0f;
      for (uint32_t i = RateFilter::TAPS_PER_RATIO / 4U; i > 0; --i) {
        re += pTap[0] * pSample[0];
        im += pTap[0] * pSample[1];
        re += pTap[1] * pSample[2];
        im += pTap[1] * pSample[3];
        re += pTap[2] * pSample[4];
        im += pTap[2] * pSample[5];
        re += pTap[3] * pSample[6];
        im += pTap[3] * pSample[7];
        pSample += 8;
        pTap += 4;
      }
      *pOut++ = sdrcomplex(re, im);
    }
  }
  m_history.retain(pIn, inputLength);
  return inputLength * m_ratio;
}
