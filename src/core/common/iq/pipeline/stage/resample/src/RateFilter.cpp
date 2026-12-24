#include "iq/resample/RateFilter.h"

#include <dsp/constants/constants.h>
#include <cmath>

namespace
{
  constexpr double CUTOFF = 5.0 / 12.0;     // 6 dB down, relative to the lower rate
  constexpr double KAISER_BETA = 10.06126;  // 0.1102 (100 dB - 8.7)

  double besselI0(double x)
  {
    double sum = 1.0;
    double term = 1.0;
    for (uint32_t k = 1; term > sum * 1e-12; ++k) {
      const double factor = x / (2.0 * k);
      term *= factor * factor;
      sum += term;
    }
    return sum;
  }
}

void
RateFilter::design(uint32_t ratio, sdrreal gain, sdrreal* pHalfTaps)
{
  const uint32_t half = ratio * TAPS_PER_RATIO / 2;
  double sum = 0.0;
  for (uint32_t i = 0; i < half; ++i) {
    // The centre is midway between two taps, so there is no 0/0 to avoid
    const double fromCentre = static_cast<double>(half) - 0.5 - i;
    const double phase = K_2PI * CUTOFF / ratio * fromCentre;
    const double position = fromCentre / half;
    const double tap = std::sin(phase) / phase * besselI0(KAISER_BETA * std::sqrt(1.0 - position * position));
    pHalfTaps[i] = static_cast<sdrreal>(tap);
    sum += 2.0 * tap;
  }
  for (uint32_t i = 0; i < half; ++i) {
    pHalfTaps[i] = static_cast<sdrreal>(pHalfTaps[i] * gain / sum);
  }
}
