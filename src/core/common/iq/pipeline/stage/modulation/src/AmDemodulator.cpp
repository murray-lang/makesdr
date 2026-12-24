#include "iq/modulation/AmDemodulator.h"

#include <dsp/constants/constants.h>
// #include <QDebug>

uint32_t
AmDemodulator::processSamples(
    const ComplexSamplesBuffer& in,
    RealSamplesRef& out,
    uint32_t inputLength)
{
  if (inputLength == 0)
  {
    return 0;
  }
  // Size before writing: the caller resizes to the returned length, which
  // would otherwise zero-fill whatever lies beyond the previous size.
  out.resize(inputLength);

  // for(uint32_t i=0; i<inputLength; i++)
  // {
  //   ampmodem_demodulate(m_demodulator, in[i], &out[i]);
  // }
  // Remove the carrier's DC with a high-pass filter that runs on from one block to the next.
  // Subtracting each block's own mean instead makes a step at every block boundary: a buzz at
  // the block rate, which is loud when the AGC is changing the gain.
  if (!m_carrierPrimed) {
    m_carrier = std::abs(in.at(0));
    m_carrierPrimed = true;
  }
  const sdrreal coefficient = static_cast<sdrreal>(K_2PI) * CARRIER_CUTOFF_HZ / static_cast<sdrreal>(m_sampleRate);
  for (uint32_t i = 0; i < inputLength; i++) {
    const sdrreal magnitude = std::abs(in.at(i));
    m_carrier += coefficient * (magnitude - m_carrier);
    out.at(i) = magnitude - m_carrier;
  }
  return inputLength;
}
