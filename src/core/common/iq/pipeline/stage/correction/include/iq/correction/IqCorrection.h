#pragma once

#include <samples/SampleTypes.h>
#include <iq/pipeline/stage/IqPipelineStage.h>
#include <settings/model/radio/iq/IqCorrectionSettings.h>

// IQ imbalance (phase, amplitude) correction, with optional automatic DC removal.
//
// Automatic DC removal subtracts a running estimate of the complex mean (I and Q offsets), which
// tracks ADC/op-amp offset drift and LO self-mixing. The estimate is a one-pole average of block
// means, updated once per block, with a time constant of about 1/dcBandwidth samples. It leaves a
// notch at DC about dcBandwidth * sampleRate / (2 * pi) Hz wide (~0.5 Hz at 1e-4 and 32 kHz).
// When it is enabled, any manual DC shift is removed along with the rest of the offset.
class IqCorrection : public IqPipelineStage
{
public:
  static constexpr sdrreal DEFAULT_DC_BANDWIDTH = 1e-4f;

  IqCorrection();
  ~IqCorrection() override = default;

  void apply(const IqCorrectionSettings& correctionSettings);

  // TODO: Add DC shift to IqCorrections message
  void setDcShift(const sdrcomplex& shift)
  {
    m_shift = shift;
  }
  [[nodiscard]] const sdrcomplex& getDcShift() const
  {
    return m_shift;
  }

  void enableAutoDcRemoval(bool enable, sdrreal bandwidth = DEFAULT_DC_BANDWIDTH);
  [[nodiscard]] bool isAutoDcRemovalEnabled() const { return m_autoDc; }
  // Current DC estimate (after any manual shift), e.g. for display.
  [[nodiscard]] const sdrcomplex& getDcEstimate() const { return m_dcEstimate; }

  uint32_t processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength) override;
  // input and output may be the same buffer.
  uint32_t processSamples(const ComplexSamplesBuffer& input, ComplexSamplesBuffer& output, uint32_t inputLength);
protected:
  sdrcomplex m_shift;
  sdrreal m_amplitudeCorrection;
  sdrreal m_phaseCorrection;

  bool m_autoDc;
  bool m_dcPrimed;              // false until the first block seeds the estimate
  sdrreal m_dcBandwidth;        // Per sample
  uint32_t m_dcCoeffBlockLength; // Block length m_dcCoeff was computed for (0: stale)
  sdrreal m_dcCoeff;            // Per block: 1 - (1 - m_dcBandwidth)^blockLength
  sdrcomplex m_dcEstimate;
};
