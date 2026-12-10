#pragma once

#include <CrossPlatformTypes.h>
#include <iq/pipeline/stage/IqPipelineStage.h>

#include <settings/model/radio/AgcSpeed.h>

// Per-sample loop bandwidths, as with liquid's agc_crcf: the gain decays with a time constant of
// about 1/bandwidth samples.
constexpr float SLOW_LOOP_BANDWIDTH = 1e-4f;
constexpr float MEDIUM_LOOP_BANDWIDTH = 1e-3f;
constexpr float FAST_LOOP_BANDWIDTH = 1e-2f;
constexpr float DEFAULT_LOOP_BANDWIDTH = MEDIUM_LOOP_BANDWIDTH;

// Block-based AGC, cheap enough for the Cortex-M4 (single-precision FPU only).
// liquid's agc_crcf did a double-precision update plus logf() and expf() on every sample. Here, each
// sample costs one power accumulation and one gain multiply. The envelope update and one sqrtf()
// happen once per block, and the gain is ramped linearly across the block to avoid zipper noise.
// The envelope tracks the input power: rising quickly (attack) and falling at the loop bandwidth
// (decay). The output is scaled to an RMS of OUTPUT_RMS.
class AgcStage : public IqPipelineStage
{
public:
  AgcStage(AgcSpeed speed = AgcSpeed::DEFAULT);

  ~AgcStage() override = default;

  void setSpeed(AgcSpeed speed);
  [[nodiscard]] AgcSpeed getSpeed() const { return m_speed; }
  [[nodiscard]] float getBandwidth() const { return m_bandwidth; }

  bool isOff() const { return m_speed == AgcSpeed::OFF; }

  uint32_t processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength) override;

  [[nodiscard]] float getGainDb() const;

  static constexpr float OUTPUT_RMS = 0.25f;  // As liquid's agc_crcf_set_scale(0.25)
  static constexpr float MAX_GAIN = 1e6f;     // 120 dB, as liquid's agc_crcf
  static constexpr float ATTACK_FACTOR = 10.0f; // Attack bandwidth relative to decay

protected:
  [[nodiscard]] float speedToBandwidth(AgcSpeed speed) const;
  void setBandwidth(AgcSpeed speed);

  void setBandwidth(float bandwidth);

private:
  // Per-block smoothing coefficient for a per-sample bandwidth: 1 - (1 - bandwidth)^blockLength.
  [[nodiscard]] static float blockCoefficient(float bandwidth, uint32_t blockLength);
  void updateCoefficients(uint32_t blockLength);

  float m_bandwidth;
  float m_envelope;     // Smoothed input power
  float m_gain;         // Gain at the end of the last block, including OUTPUT_RMS
  uint32_t m_coeffBlockLength; // Block length the coefficients below were computed for (0: stale)
  float m_attackCoeff;
  float m_decayCoeff;
  atomic<float> m_lastGain; // Excluding OUTPUT_RMS, for the S-meter
  AgcSpeed m_speed;
};
