#include <gtest/gtest.h>

#include <iq/oscillator/OscillatorMixer.h>

#include <algorithm>
#include <cmath>
#include <complex>
#include <vector>

namespace
{
constexpr uint32_t SAMPLE_RATE = 192000;

/** What sample n should be. */
std::complex<double>
ideal(int32_t frequency, uint64_t n)
{
  const double cycles = std::fmod(static_cast<double>(frequency) * static_cast<double>(n), SAMPLE_RATE) / SAMPLE_RATE;
  return std::polar(1.0, 2.0 * M_PI * cycles);
}

double
error(const sdrcomplex& actual, const std::complex<double>& expected)
{
  return std::abs(std::complex<double>(actual) - expected);
}
} // namespace

class OscillatorFrequencies : public testing::TestWithParam<int32_t>
{
};

TEST_P(OscillatorFrequencies, FollowsTheIdealSinusoid)
{
  Oscillator oscillator(SAMPLE_RATE, GetParam());
  double worst = 0.0;
  for (uint32_t n = 0; n < SAMPLE_RATE / 10; ++n, ++oscillator) {
    worst = std::max(worst, error(oscillator.getState(), ideal(GetParam(), n)));
  }
  EXPECT_LT(worst, 2e-3); // includes phase drift: a frequency error of a few mHz
}

TEST_P(OscillatorFrequencies, FrequencyIsWithinFiveMillihertz)
{
  Oscillator oscillator(SAMPLE_RATE, GetParam());
  for (uint32_t n = 0; n < SAMPLE_RATE; ++n) {
    ++oscillator;
  }
  // The phase error after one second. Small enough that it can't have wrapped unnoticed,
  // given that FollowsTheIdealSinusoid checks every sample of the start.
  const double drift = std::arg(std::complex<double>(oscillator.getState()) / ideal(GetParam(), SAMPLE_RATE));
  EXPECT_LT(std::abs(drift), 2.0 * M_PI * 0.005);
}

TEST_P(OscillatorFrequencies, AmplitudeHoldsForAMinute)
{
  Oscillator oscillator(SAMPLE_RATE, GetParam());
  for (uint32_t n = 0; n < 60U * SAMPLE_RATE; ++n) {
    ++oscillator;
  }
  EXPECT_NEAR(std::abs(oscillator.getState()), 1.0f, 1e-5f);
}

INSTANTIATE_TEST_SUITE_P(Frequencies, OscillatorFrequencies,
                         testing::Values(1, -1, 700, -1900, 24000, -24000, 80001, -95999));

TEST(OscillatorTest, ZeroFrequencyIsConstant)
{
  Oscillator oscillator(SAMPLE_RATE, 0);
  for (uint32_t n = 0; n < 1000; ++n) {
    ++oscillator;
  }
  EXPECT_LT(error(oscillator.getState(), { 1.0, 0.0 }), 1e-6);
}

TEST(OscillatorTest, RetuningKeepsThePhase)
{
  Oscillator oscillator(SAMPLE_RATE, 24000);
  for (uint32_t n = 0; n < 1001; ++n) {
    ++oscillator;
  }
  const sdrcomplex before = oscillator.getState();
  oscillator.setFrequency(25000);
  EXPECT_EQ(before, oscillator.getState());
}

TEST(OscillatorTest, MixMatchesSampleBySampleWhateverTheBlockLength)
{
  constexpr uint32_t LENGTH = 3000;
  std::vector<sdrcomplex> in(LENGTH);
  for (uint32_t i = 0; i < LENGTH; ++i) {
    in[i] = sdrcomplex(std::sin(0.1f * i), std::cos(0.37f * i));
  }
  for (const uint32_t block : { 1U, 7U, 255U, 256U, 257U, 1024U, LENGTH }) {
    Oscillator bySample(SAMPLE_RATE, -31000);
    Oscillator byBlock(SAMPLE_RATE, -31000);
    std::vector<sdrcomplex> out(LENGTH);
    for (uint32_t start = 0; start < LENGTH; start += block) {
      byBlock.mix(&in[start], &out[start], std::min(block, LENGTH - start));
    }
    for (uint32_t i = 0; i < LENGTH; ++i, ++bySample) {
      ASSERT_LT(std::abs(out[i] - bySample * in[i]), 1e-5f) << "block " << block << ", sample " << i;
    }
  }
}

TEST(OscillatorTest, MixerMovesATone)
{
  constexpr uint32_t LENGTH = 1024;
  ComplexPingPongBuffers buffers;
  for (uint32_t i = 0; i < LENGTH; ++i) {
    buffers.input()[i] = sdrcomplex(ideal(24000, i));
  }
  OscillatorMixer mixer(SAMPLE_RATE, -24000);
  ASSERT_EQ(mixer.processSamples(buffers, LENGTH), LENGTH);
  for (uint32_t i = 0; i < LENGTH; ++i) {
    ASSERT_LT(error(buffers.output()[i], { 1.0, 0.0 }), 1e-3) << i;
  }
}
