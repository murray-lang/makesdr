#pragma once

#include <samples/SampleTypes.h>

/**
 * A complex sinusoid, e^(j 2 pi f t). Each sample is the previous one rotated by a fixed
 * angle, which is far cheaper than a sine and a cosine per sample.
 */
class Oscillator
{
public:
  Oscillator();
  Oscillator(uint32_t sampleRate, int32_t frequency);

  Oscillator& initialise(uint32_t sampleRate, int32_t frequency);
  Oscillator& setSampleRate(int32_t sampleRate);
  Oscillator& setFrequency(int32_t frequency);
  [[nodiscard]] int32_t     getFrequency() const { return m_frequency; }
  Oscillator& increment()
  {
    const sdrreal re = m_state.real();
    const sdrreal im = m_state.imag();
    m_state = sdrcomplex(re * m_step.real() - im * m_step.imag(), re * m_step.imag() + im * m_step.real());
    if (--m_untilNormalised == 0) {
      normalise();
    }
    return *this;
  }

  /** out[i] = in[i] x the oscillator, advancing it by length samples. */
  void mix(const sdrcomplex* pIn, sdrcomplex* pOut, uint32_t length);

  Oscillator& reset();

  [[nodiscard]] const sdrcomplex& getState() const { return m_state; }
  Oscillator& operator++() { return increment(); }
  explicit operator const sdrcomplex& () const  { return m_state; }
  sdrcomplex operator * (const sdrcomplex& rhs) const { return m_state * rhs; }
//    complex operator * (const complex& rhs) const {
//        return complex(
//            rhs.real() * m_state.real() - rhs.imag() * m_state.imag(),
//            rhs.real() * m_state.imag() + rhs.imag() * m_state.real()
//        );
//    }
    sdrcomplex operator + (const sdrcomplex& rhs) const { return m_state + rhs; }
    sdrcomplex operator - (const sdrcomplex& rhs) const { return m_state - rhs; }

    sdrcomplex operator + (sdrreal rhs) const { return m_state + rhs; }
    sdrcomplex operator - (sdrreal rhs) const { return m_state - rhs; }
//    Oscillator& operator *= (const complex& rhs) {
//        m_state *= rhs;
//        return *this;
//    }
//    Oscillator& operator += (const complex& rhs) {
//        m_state += rhs;
//        return *this;
//    }
    //complex& multiply(const _complex& rhs, complex& result);
    //complex& add(const complex& rhs, complex& result);


protected:
  // Rounding errors in the rotation slowly change the amplitude, so correct it now and then
  static constexpr uint32_t NORMALISE_INTERVAL = 256;

  void updateStep();
  void normalise();

protected:
  uint32_t m_sampleRate;
  int32_t m_frequency;
  sdrcomplex m_state;
  sdrcomplex m_step;           // rotation per sample
  uint32_t m_untilNormalised;  // samples
};
