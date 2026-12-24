#pragma once

#include <samples/SampleTypes.h>
#include <cstdint>

/**
 * The low-pass filter for changing the sample rate by a whole number, up or down, designed
 * relative to the lower of the two rates:
 *   flat (0.1 dB) to 0.29 x that rate, 6 dB down at 0.417 x, 100 dB down from 0.55 x.
 * At 24 kHz that is 7, 10 and 13.2 kHz. What little aliasing there is thus falls above
 * 0.45 x, i.e. 10.8 kHz.
 */
namespace RateFilter
{
  constexpr uint32_t MAX_RATIO = 8;        // 192 kHz <-> 24 kHz
  constexpr uint32_t TAPS_PER_RATIO = 24;  // length, in samples at the lower rate
  constexpr uint32_t MAX_TAPS = TAPS_PER_RATIO * MAX_RATIO;

  /**
   * The first half of the ratio x TAPS_PER_RATIO taps; the second half mirrors it. The
   * whole filter's gain at 0 Hz is `gain`.
   */
  void design(uint32_t ratio, sdrreal gain, sdrreal* pHalfTaps);
}
