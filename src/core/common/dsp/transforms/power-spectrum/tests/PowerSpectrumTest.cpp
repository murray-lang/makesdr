#include <gtest/gtest.h>

#include <dsp/transforms/power-spectrum/PowerSpectrumT.h>

#include <algorithm>
#include <cmath>
#include <complex>
#include <random>
#include <vector>

namespace
{
constexpr uint32_t SIZE = 1024;
constexpr float FLOOR = -120.0f;
constexpr float CEILING = 0.0f;

/** A spectrum in dB, precise enough to compare: PowerSpectrumT's own output is quantised. */
std::vector<double>
spectrumDb(const std::vector<sdrcomplex>& samples)
{
  PowerSpectrumT<uint16_t, SIZE> spectrum(FLOOR, CEILING);
  std::vector<uint16_t> bins(SIZE);
  EXPECT_EQ(spectrum.accumulate(samples.data(), SIZE), SIZE);
  EXPECT_TRUE(spectrum.render(bins.data()));
  std::vector<double> db(SIZE);
  std::transform(bins.begin(), bins.end(), db.begin(), [](uint16_t bin) {
    return FLOOR + bin * static_cast<double>(CEILING - FLOOR) / 65535.0;
  });
  return db;
}

std::vector<sdrcomplex>
tone(double bin, double amplitude)
{
  std::vector<sdrcomplex> samples(SIZE);
  for (uint32_t n = 0; n < SIZE; ++n) {
    samples[n] = sdrcomplex(std::polar(amplitude, 2.0 * M_PI * bin * n / SIZE));
  }
  return samples;
}
} // namespace

TEST(PowerSpectrumTest, ToneIsInTheRightPlaceAtTheRightLevel)
{
  // Positive and negative frequencies: DC is in the middle
  for (const int bin : { 100, -300 }) {
    const auto db = spectrumDb(tone(bin, 0.1));
    const auto peak = std::max_element(db.begin(), db.end());
    EXPECT_EQ(peak - db.begin(), static_cast<int>(SIZE / 2) + bin);
    EXPECT_NEAR(*peak, -20.0, 0.05);
  }
}

TEST(PowerSpectrumTest, ToneBetweenBinsDoesNotLeak)
{
  // Without a window this would be about -56dB at 200 bins away
  const auto db = spectrumDb(tone(100.5, 1.0));
  EXPECT_LT(db[SIZE / 2 + 300], -110.0);
  EXPECT_LT(db[SIZE / 2 - 100], -110.0);
}

TEST(PowerSpectrumTest, MatchesFftsOwnHannWindow)
{
  std::mt19937 random(1);
  std::normal_distribution<float> normal(0.0f, 0.01f);
  std::vector<sdrcomplex> samples(SIZE);
  for (auto& sample : samples) {
    sample = { normal(random), normal(random) };
  }
  std::vector<sdrcomplex> expected(SIZE);
  Fft<SIZE> fft(WindowType::HANNING);
  fft.transform(samples.data(), expected.data(), SIZE, true, true);

  const auto db = spectrumDb(samples);
  for (uint32_t i = 0; i < SIZE; ++i) {
    // Twice the magnitude, to make up for the window
    const double power = 4.0 * std::norm(std::complex<double>(expected[(i + SIZE / 2) % SIZE]));
    EXPECT_NEAR(db[i], 10.0 * std::log10(power), 0.01) << "bin " << i;
  }
}
