#include "iq/oscillator/Oscillator.h"
#include <dsp/constants/constants.h>
#include <algorithm>
#include <cmath>

Oscillator::Oscillator()
  : Oscillator(192000, 2700)
{
}

Oscillator::Oscillator(uint32_t sampleRate, int32_t frequency)
  : m_sampleRate(sampleRate)
  , m_frequency(frequency)
  , m_state(1.0f, 0.0f)
  , m_step(1.0f, 0.0f)
  , m_untilNormalised(NORMALISE_INTERVAL)
{
  updateStep();
}

Oscillator&
Oscillator::initialise(uint32_t sampleRate, int32_t frequency)
{
  m_sampleRate = sampleRate;
  m_frequency = frequency;
  updateStep();
  return reset();
}

Oscillator&
Oscillator::setSampleRate(int32_t sampleRate)
{
  m_sampleRate = sampleRate;
  updateStep();
  return *this;
}

Oscillator&
Oscillator::setFrequency(int32_t frequency)
{
  // The phase carries on from where it is, so retuning doesn't click.
  m_frequency = frequency;
  updateStep();
  return *this;
}

Oscillator&
Oscillator::reset()
{
  m_state = sdrcomplex(1.0f, 0.0f);
  m_untilNormalised = NORMALISE_INTERVAL;
  return *this;
}

void
Oscillator::updateStep()
{
  const double angle = K_2PI * static_cast<double>(m_frequency) / static_cast<double>(m_sampleRate);
  m_step = sdrcomplex(static_cast<sdrreal>(std::cos(angle)), static_cast<sdrreal>(std::sin(angle)));
}

void
Oscillator::normalise()
{
  // One step of Newton's method for 1/|state|: exact enough this close to 1.
  const sdrreal re = m_state.real();
  const sdrreal im = m_state.imag();
  const sdrreal scale = 1.5f - 0.5f * (re * re + im * im);
  m_state = sdrcomplex(re * scale, im * scale);
  m_untilNormalised = NORMALISE_INTERVAL;
}

void
Oscillator::mix(const sdrcomplex* pIn, sdrcomplex* pOut, uint32_t length)
{
  // Real arithmetic on local copies: std::complex multiplication checks for NaNs, by way of a
  // function call, and the compiler can't keep members in registers.
  const sdrreal stepRe = m_step.real();
  const sdrreal stepIm = m_step.imag();
  while (length > 0) {
    const uint32_t count = std::min(length, m_untilNormalised);
    sdrreal re = m_state.real();
    sdrreal im = m_state.imag();
    for (uint32_t i = 0; i < count; ++i) {
      const sdrreal inRe = pIn[i].real();
      const sdrreal inIm = pIn[i].imag();
      pOut[i] = sdrcomplex(inRe * re - inIm * im, inRe * im + inIm * re);
      const sdrreal nextRe = re * stepRe - im * stepIm;
      im = re * stepIm + im * stepRe;
      re = nextRe;
    }
    m_state = sdrcomplex(re, im);
    m_untilNormalised -= count;
    if (m_untilNormalised == 0) {
      normalise();
    }
    pIn += count;
    pOut += count;
    length -= count;
  }
}
