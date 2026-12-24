#pragma once

#include "RateFilter.h"
#include "SampleHistory.h"

/** Divides the sample rate by a whole number from 2 to RateFilter::MAX_RATIO. */
class Decimator
{
public:
  explicit Decimator(uint32_t ratio);

  /** Blocks may be of any length, and needn't be multiples of the ratio. Returns the output length. */
  uint32_t process(const sdrcomplex* pIn, sdrcomplex* pOut, uint32_t inputLength);

private:
  uint32_t m_ratio;
  uint32_t m_next;  // index in the coming block of the sample that completes the next output
  sdrreal m_halfTaps[RateFilter::MAX_TAPS / 2];
  SampleHistory<RateFilter::MAX_TAPS> m_history;
};
