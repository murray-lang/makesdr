#include "iq/agc/AgcStage.h"

#include <algorithm>
#include <cmath>

namespace
{
  constexpr float MIN_ENVELOPE = 1.0f / (AgcStage::MAX_GAIN * AgcStage::MAX_GAIN); // Gain clamps here
}

AgcStage::AgcStage(AgcSpeed speed)
  : m_bandwidth(DEFAULT_LOOP_BANDWIDTH)
  , m_envelope(1.0f)
  , m_gain(OUTPUT_RMS)
  , m_coeffBlockLength(0)
  , m_attackCoeff(0.0f)
  , m_decayCoeff(0.0f)
  , m_lastGain(1.0f)
  , m_speed(speed)
{
  setBandwidth(speed);
}

void
AgcStage::setSpeed(AgcSpeed speed)
{
  m_speed = speed;
  setBandwidth(speed);
}

float
AgcStage::blockCoefficient(float bandwidth, uint32_t blockLength)
{
  if (bandwidth >= 1.0f) {
    return 1.0f;
  }
  // 1 - (1 - bw)^N, computed accurately for small bw
  return -std::expm1(static_cast<float>(blockLength) * std::log1p(-bandwidth));
}

void
AgcStage::updateCoefficients(uint32_t blockLength)
{
  m_decayCoeff = blockCoefficient(m_bandwidth, blockLength);
  m_attackCoeff = blockCoefficient(std::min(1.0f, m_bandwidth * ATTACK_FACTOR), blockLength);
  m_coeffBlockLength = blockLength;
}

uint32_t
AgcStage::processSamples(ComplexPingPongBuffers& buffers, uint32_t inputLength)
{
  if (m_speed == AgcSpeed::OFF) {
    buffers.flip(); // The pipeline flips again, leaving the input in place.
    return inputLength;
  }
  if (inputLength == 0) {
    return 0;
  }
  if (inputLength != m_coeffBlockLength) {
    updateCoefficients(inputLength); // Block lengths are mostly constant, so this is rare.
  }

  const ComplexSamplesBuffer& input = buffers.input();
  ComplexSamplesBuffer& output = buffers.output();

  // Block input power. Not std::norm(): without -ffast-math, libstdc++ computes it via abs().
  float sum = 0.0f;
  for (uint32_t i = 0; i < inputLength; ++i) {
    const float re = input[i].real();
    const float im = input[i].imag();
    sum += re * re + im * im;
  }
  const float power = sum / static_cast<float>(inputLength);

  const float coeff = (power > m_envelope) ? m_attackCoeff : m_decayCoeff;
  m_envelope += coeff * (power - m_envelope);
  m_envelope = std::max(m_envelope, MIN_ENVELOPE);

  const float targetGain = std::min(1.0f / std::sqrt(m_envelope), MAX_GAIN);

  // Ramp from the previous block's gain to this block's.
  const float endGain = targetGain * OUTPUT_RMS;
  float gain = m_gain;
  const float step = (endGain - gain) / static_cast<float>(inputLength);
  for (uint32_t i = 0; i < inputLength; ++i) {
    gain += step;
    output[i] = input[i] * gain;
  }
  m_gain = endGain;

  m_lastGain.store(targetGain, xtl::memory_order_relaxed);
  return inputLength;
}

float
AgcStage::getGainDb() const
{
  const float g = std::max(m_lastGain.load(xtl::memory_order_relaxed), 1e-20f);
  return 20.0f * std::log10(g);
}

float
AgcStage::speedToBandwidth(AgcSpeed speed) const
{
  switch (speed) {
  case AgcSpeed::FAST:
    return FAST_LOOP_BANDWIDTH;
  case AgcSpeed::MEDIUM:
    return MEDIUM_LOOP_BANDWIDTH;
  case AgcSpeed::SLOW:
    return SLOW_LOOP_BANDWIDTH;
  default:
    return DEFAULT_LOOP_BANDWIDTH;
  }
}

void
AgcStage::setBandwidth(AgcSpeed speed)
{
  setBandwidth(speedToBandwidth(speed));
}

void
AgcStage::setBandwidth(float bandwidth)
{
  m_bandwidth = bandwidth;
  m_coeffBlockLength = 0; // Recompute the block coefficients on the next block.
}
