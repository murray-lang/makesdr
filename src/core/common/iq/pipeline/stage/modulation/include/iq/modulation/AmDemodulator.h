#pragma once

#include "Demodulator.h"
// #include <liquid/liquid.h>


class AmDemodulator : public Demodulator
{
public:
  AmDemodulator(const Mode::Proto& mode, uint32_t sampleRate)
   : Demodulator(mode, sampleRate)
    , m_carrier(0.0f)
    , m_carrierPrimed(false)
    // , m_demodulator(nullptr)
  {
    // m_demodulator = ampmodem_create(0.5f, LIQUID_AMPMODEM_DSB, 0);
  }
  ~AmDemodulator() override
  {
    // ampmodem_destroy(m_demodulator);
  }

  uint32_t processSamples(
      const ComplexSamplesBuffer& in,
      RealSamplesRef& out,
      uint32_t inputLength
  ) override;

protected:
  static constexpr sdrreal CARRIER_CUTOFF_HZ = 30.0f;

  sdrreal m_carrier;      // running average of the magnitude
  bool m_carrierPrimed;
  // ampmodem m_demodulator;
};
