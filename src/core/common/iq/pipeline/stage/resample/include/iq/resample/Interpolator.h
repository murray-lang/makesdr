#pragma once

#include "RateFilter.h"
#include "SampleHistory.h"

/** Multiplies the sample rate by a whole number from 2 to RateFilter::MAX_RATIO. */
class Interpolator
{
public:
  explicit Interpolator(uint32_t ratio);

  /** pOut needs room for inputLength x ratio samples, which is the length returned. */
  uint32_t process(const sdrcomplex* pIn, sdrcomplex* pOut, uint32_t inputLength);

private:
  uint32_t m_ratio;
  // One short filter per output sample between two inputs, in the order of the samples they
  // multiply (oldest first)
  sdrreal m_taps[RateFilter::MAX_RATIO][RateFilter::TAPS_PER_RATIO];
  SampleHistory<RateFilter::TAPS_PER_RATIO> m_history;
};
