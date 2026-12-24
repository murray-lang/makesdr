#include <gtest/gtest.h>

#include <iq/resample/Resampler.h>

#include <algorithm>
#include <cmath>
#include <complex>
#include <vector>

namespace
{
struct Rates
{
  uint32_t in;
  uint32_t out;
};

std::ostream&
operator<<(std::ostream& stream, const Rates& rates)
{
  return stream << rates.in << " to " << rates.out;
}

std::vector<sdrcomplex>
tone(double hz, uint32_t rate, uint32_t length)
{
  std::vector<sdrcomplex> samples(length);
  for (uint32_t i = 0; i < length; ++i) {
    samples[i] = sdrcomplex(std::polar(1.0, 2.0 * M_PI * std::fmod(hz * i, rate) / rate));
  }
  return samples;
}

std::vector<sdrcomplex>
resample(Resampler& resampler, const std::vector<sdrcomplex>& in, uint32_t block)
{
  static ComplexPingPongBuffers buffers;
  std::vector<sdrcomplex> out;
  for (size_t start = 0; start < in.size(); start += block) {
    const uint32_t length = std::min<size_t>(block, in.size() - start);
    buffers.reset();
    std::copy_n(in.begin() + start, length, buffers.input().begin());
    const uint32_t count = resampler.processSamples(buffers, length);
    buffers.flip(); // as IqPipeline does after each stage
    out.insert(out.end(), buffers.input().begin(), buffers.input().begin() + count);
  }
  return out;
}

/** dB, after the filter has filled. */
double
level(const std::vector<sdrcomplex>& samples)
{
  constexpr size_t SETTLE = 64;
  double sum = 0.0;
  for (size_t i = SETTLE; i < samples.size(); ++i) {
    sum += std::norm(std::complex<double>(samples[i]));
  }
  return 10.0 * std::log10(sum / (samples.size() - SETTLE) + 1e-30);
}

/** dB of one frequency within samples. */
double
levelAt(double hz, uint32_t rate, const std::vector<sdrcomplex>& samples)
{
  constexpr size_t SETTLE = 200;
  std::complex<double> sum = 0.0;
  double weights = 0.0;
  const size_t length = samples.size() - SETTLE;
  for (size_t i = 0; i < length; ++i) {
    const double x = 2.0 * M_PI * i / length; // Blackman-Harris
    const double w = 0.35875 - 0.48829 * std::cos(x) + 0.14128 * std::cos(2 * x) - 0.01168 * std::cos(3 * x);
    sum += w * std::complex<double>(samples[SETTLE + i]) * std::polar(1.0, -2.0 * M_PI * std::fmod(hz * i, rate) / rate);
    weights += w;
  }
  return 20.0 * std::log10(std::abs(sum) / weights + 1e-15);
}
} // namespace

class DecimationRates : public testing::TestWithParam<Rates>
{
};

TEST_P(DecimationRates, PassesTheBandAndRejectsAliases)
{
  const auto [in, out] = GetParam();
  Resampler resampler;
  ASSERT_EQ(resampler.configure(in, out), out);
  const uint32_t length = in / 4;
  for (const double fraction : { 0.0, 0.05, 0.2, 0.28, -0.28 }) {
    EXPECT_NEAR(level(resample(resampler, tone(fraction * out, in, length), 1024)), 0.0, 0.15) << fraction;
  }
  for (double hz = 0.56 * out; hz < in / 2.0; hz += 0.0371 * out) {
    EXPECT_LT(level(resample(resampler, tone(hz, in, length), 1024)), -98.0) << hz;
    EXPECT_LT(level(resample(resampler, tone(-hz, in, length), 1024)), -98.0) << -hz;
  }
}

INSTANTIATE_TEST_SUITE_P(Rates, DecimationRates,
                         testing::Values(Rates{ 192000, 24000 }, Rates{ 96000, 24000 }, Rates{ 192000, 48000 },
                                         Rates{ 48000, 24000 }, Rates{ 96000, 32000 }));

class InterpolationRates : public testing::TestWithParam<Rates>
{
};

TEST_P(InterpolationRates, KeepsTheToneAndSuppressesItsImages)
{
  const auto [in, out] = GetParam();
  for (const double fraction : { 0.01, 0.2, -0.28 }) {
    const double hz = fraction * in;
    Resampler resampler;
    ASSERT_EQ(resampler.configure(in, out), out);
    const auto samples = resample(resampler, tone(hz, in, in / 4), 128);
    ASSERT_EQ(samples.size(), out / 4);
    EXPECT_NEAR(levelAt(hz, out, samples), 0.0, 0.15) << hz;
    for (uint32_t image = 1; image < out / in; ++image) {
      EXPECT_LT(levelAt(hz + image * static_cast<double>(in), out, samples), -98.0) << hz << ", image " << image;
    }
  }
}

INSTANTIATE_TEST_SUITE_P(Rates, InterpolationRates,
                         testing::Values(Rates{ 24000, 96000 }, Rates{ 24000, 192000 }, Rates{ 48000, 192000 },
                                         Rates{ 24000, 48000 }));

TEST(ResamplerTest, BlockLengthMakesNoDifference)
{
  for (const Rates rates : { Rates{ 192000, 24000 }, Rates{ 96000, 24000 }, Rates{ 24000, 96000 } }) {
    std::vector<sdrcomplex> in = tone(3210.0, rates.in, 3000);
    const auto extra = tone(-5000.0, rates.in, 3000);
    std::transform(in.begin(), in.end(), extra.begin(), in.begin(), std::plus<>());
    Resampler reference;
    reference.configure(rates.in, rates.out);
    const auto expected = resample(reference, in, 480);
    for (const uint32_t block : { 1U, 3U, 7U, 8U, 95U, 96U, 191U, 192U, 193U, 500U }) {
      Resampler resampler;
      resampler.configure(rates.in, rates.out);
      ASSERT_EQ(resample(resampler, in, block), expected) << rates << ", block " << block;
    }
  }
}

TEST(ResamplerTest, UpThenDownGivesTheSignalBack)
{
  Resampler up;
  Resampler down;
  up.configure(24000, 96000);
  down.configure(96000, 24000);
  const auto in = tone(1000.0, 24000, 6000);
  const auto out = resample(down, resample(up, in, 256), 1024);
  ASSERT_EQ(out.size(), in.size());
  // Together they delay by about 24 samples at 24 kHz; the phase says exactly
  EXPECT_NEAR(levelAt(1000.0, 24000, out), 0.0, 0.05);
}

TEST(ResamplerTest, EqualRatesPassStraightThrough)
{
  Resampler resampler;
  EXPECT_EQ(resampler.configure(48000, 48000), 48000U);
  const auto in = tone(1000.0, 48000, 1000);
  EXPECT_EQ(resample(resampler, in, 256), in);
}

TEST(ResamplerTest, OtherRatiosStillWorkOnLinux)
{
  Resampler resampler;
  ASSERT_EQ(resampler.configure(192000, 44100), 44100U);
  const auto out = resample(resampler, tone(5000.0, 192000, 48000), 1024);
  EXPECT_NEAR(static_cast<double>(out.size()), 48000.0 * 44100 / 192000, 2.0);
  EXPECT_NEAR(levelAt(5000.0, 44100, out), 0.0, 0.2);
  // and again as a whole-number ratio
  ASSERT_EQ(resampler.configure(192000, 48000), 48000U);
  EXPECT_EQ(resample(resampler, tone(5000.0, 192000, 48000), 1024).size(), 12000U);
}
