#include "iq/resample/Decimator.h"

Decimator::Decimator(uint32_t ratio)
  : m_ratio(ratio)
  , m_next(ratio - 1U)
{
  RateFilter::design(ratio, 1.0f, m_halfTaps);
  m_history.reset(ratio * RateFilter::TAPS_PER_RATIO);
}

uint32_t
Decimator::process(const sdrcomplex* pIn, sdrcomplex* pOut, uint32_t inputLength)
{
  static_assert(RateFilter::TAPS_PER_RATIO % 8 == 0, "The loop below is unrolled by 4 pairs");
  const uint32_t taps = m_ratio * RateFilter::TAPS_PER_RATIO;

  m_history.append(pIn, inputLength);
  uint32_t outputLength = 0;
  uint32_t last = m_next;
  for (; last < inputLength; last += m_ratio) {
    // The taps are symmetrical, so add the samples in pairs, from both ends inwards
    const auto* pFirst = reinterpret_cast<const sdrreal*>(m_history.windowEndingAt(pIn, last));
    const sdrreal* pLast = pFirst + 2U * (taps - 1U);
    const sdrreal* pTap = m_halfTaps;
    sdrreal re = 0.0f;
    sdrreal im = 0.0f;
    for (uint32_t i = taps / 8U; i > 0; --i) {
      re += pTap[0] * (pFirst[0] + pLast[0]);
      im += pTap[0] * (pFirst[1] + pLast[1]);
      re += pTap[1] * (pFirst[2] + pLast[-2]);
      im += pTap[1] * (pFirst[3] + pLast[-1]);
      re += pTap[2] * (pFirst[4] + pLast[-4]);
      im += pTap[2] * (pFirst[5] + pLast[-3]);
      re += pTap[3] * (pFirst[6] + pLast[-6]);
      im += pTap[3] * (pFirst[7] + pLast[-5]);
      pFirst += 8;
      pLast -= 8;
      pTap += 4;
    }
    pOut[outputLength++] = sdrcomplex(re, im);
  }
  m_next = last - inputLength;
  m_history.retain(pIn, inputLength);
  return outputLength;
}
