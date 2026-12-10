#include "iq/correction/IqCorrection.h"

#include <algorithm>
#include <cmath>

IqCorrection::IqCorrection()
  : m_shift(0.0, 0.0)
  , m_amplitudeCorrection(0.0)
  , m_phaseCorrection(0.0)
  , m_autoDc(false)
  , m_dcPrimed(false)
  , m_dcBandwidth(DEFAULT_DC_BANDWIDTH)
  , m_dcCoeffBlockLength(0)
  , m_dcCoeff(0.0)
  , m_dcEstimate(0.0, 0.0)
{
}

void IqCorrection::apply(const IqCorrectionSettings& correctionSettings)
{
  if (correctionSettings.hasAmplitude()) {
    m_amplitudeCorrection = correctionSettings.amplitude();
  }
  if (correctionSettings.hasPhase()) {
    m_phaseCorrection = correctionSettings.phase();
  }
  if (correctionSettings.hasDcShift()) {
    m_shift = correctionSettings.dcShift();
  }
}

void
IqCorrection::enableAutoDcRemoval(bool enable, sdrreal bandwidth)
{
  m_autoDc = enable;
  m_dcBandwidth = std::clamp(bandwidth, static_cast<sdrreal>(1e-7), static_cast<sdrreal>(1.0));
  m_dcCoeffBlockLength = 0;
  m_dcPrimed = false;
  m_dcEstimate = sdrcomplex(0.0, 0.0);
}

uint32_t
IqCorrection::processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength)
{
  auto& input = buffers.input();
  auto& output = buffers.output();
  return processSamples(input, output, inputLength);
}

uint32_t
IqCorrection::processSamples(const ComplexSamplesBuffer& input, ComplexSamplesBuffer& output,
                                      uint32_t inputLength)
{
  if (inputLength == 0) {
    return 0;
  }

  if (m_autoDc) {
    // Block mean, including any manual shift. Accumulate I and Q separately as reals, so that
    // the M4 doesn't go through std::complex operators.
    sdrreal sumI = 0.0f;
    sdrreal sumQ = 0.0f;
    for (uint32_t i = 0; i < inputLength; ++i) {
      sumI += input[i].real();
      sumQ += input[i].imag();
    }
    const sdrreal invN = static_cast<sdrreal>(1.0) / static_cast<sdrreal>(inputLength);
    const sdrcomplex blockMean = sdrcomplex(sumI * invN, sumQ * invN) + m_shift;

    if (!m_dcPrimed) {
      m_dcEstimate = blockMean; // Seed from the first block rather than settling from zero.
      m_dcPrimed = true;
    } else {
      if (inputLength != m_dcCoeffBlockLength) {
        m_dcCoeff = -std::expm1(static_cast<sdrreal>(inputLength) * std::log1p(-m_dcBandwidth));
        m_dcCoeffBlockLength = inputLength;
      }
      m_dcEstimate += m_dcCoeff * (blockMean - m_dcEstimate);
    }
  }
  const sdrcomplex offset = m_autoDc ? (m_shift - m_dcEstimate) : m_shift;
  const sdrreal offsetI = offset.real();
  const sdrreal offsetQ = offset.imag();

  const sdrreal gain = static_cast<sdrreal>(1.0) + m_amplitudeCorrection;

  // Compute phase components.
  const std::complex<sdrreal> phasePhasor = std::polar(static_cast<sdrreal>(1.0), m_phaseCorrection);
  const sdrreal cosPhi = phasePhasor.real();
  const sdrreal sinPhi = phasePhasor.imag();
  // Protect against divide by zero if phase is exactly 90 degrees (unlikely in practice)
  const bool correctPhase = std::abs(cosPhi) > static_cast<sdrreal>(1e-6);
  const sdrreal invCosPhi = correctPhase ? static_cast<sdrreal>(1.0) / cosPhi : static_cast<sdrreal>(1.0);
  const sdrreal effectiveSinPhi = correctPhase ? sinPhi : static_cast<sdrreal>(0.0);

  for (uint32_t i = 0; i < inputLength; ++i) {
    // Remove DC first, so that it doesn't leak between I and Q through the phase correction.
    const sdrreal iVal = input[i].real() + offsetI;
    const sdrreal qVal = input[i].imag() + offsetQ;

    // Apply IQ Imbalance Correction
    // 1. Remove the part of I that "leaked" into Q due to non-orthogonality (Phase Correction).
    //    Formula: Q_new = (Q_old - I * sin(phi)) / cos(phi)
    // 2. Normalize the gain of Q to match I (Amplitude Correction).
    const sdrreal qCorrected = (qVal - iVal * effectiveSinPhi) * invCosPhi * gain;

    output[i] = {iVal, qCorrected};
  }
  return inputLength;
}
