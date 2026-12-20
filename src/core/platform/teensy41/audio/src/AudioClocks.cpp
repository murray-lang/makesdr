#include "teensy41/audio/AudioClocks.h"

#include "fsl_clock.h"
#include "fsl_iomuxc.h"

namespace teensy41::audio {

void
initAudioPll()
{
  static bool initialised = false;
  if (initialised) {
    return;
  }
  // 24 MHz x (32 + 96/125) = 786.432 MHz
  const clock_audio_pll_config_t config = {
    .loopDivider = 32,
    .postDivider = 1,
    .numerator = 96,
    .denominator = 125,
    .src = kCLOCK_PllClkSrc24M,
  };
  CLOCK_InitAudioPll(&config);
  initialised = true;
}

bool
configureSaiMclk(I2S_Type* sai, uint32_t mclkHz)
{
  if (mclkHz == 0 || (AUDIO_PLL_HZ % mclkHz) != 0) {
    return false;
  }
  const uint32_t ratio = AUDIO_PLL_HZ / mclkHz;
  uint32_t pre = 0;
  uint32_t post = 0;
  for (uint32_t p = 8; p >= 1; --p) {
    if ((ratio % p) == 0 && (ratio / p) <= 64) {
      pre = p;
      post = ratio / p;
      break;
    }
  }
  if (pre == 0) {
    return false;
  }

  initAudioPll();

  // Clock root mux value 2 = PLL4 (0 = PLL3 PFD0, 1 = PLL5).
  if (sai == SAI1) {
    CLOCK_DisableClock(kCLOCK_Sai1);
    CLOCK_SetMux(kCLOCK_Sai1Mux, 2);
    CLOCK_SetDiv(kCLOCK_Sai1PreDiv, pre - 1);
    CLOCK_SetDiv(kCLOCK_Sai1Div, post - 1);
    // MCLK1 = SAI1 clock root, and drive it out on the MCLK pin.
    IOMUXC_SetSaiMClkClockSource(IOMUXC_GPR, kIOMUXC_GPR_SAI1MClk1Sel, 0);
    IOMUXC_EnableMode(IOMUXC_GPR, kIOMUXC_GPR_SAI1MClkOutputDir, true);
  }
  else if (sai == SAI2) {
    CLOCK_DisableClock(kCLOCK_Sai2);
    CLOCK_SetMux(kCLOCK_Sai2Mux, 2);
    CLOCK_SetDiv(kCLOCK_Sai2PreDiv, pre - 1);
    CLOCK_SetDiv(kCLOCK_Sai2Div, post - 1);
    // SAI2's MCLK1 is its own clock root; MCLK3 select as PJRC's audio library sets it.
    IOMUXC_SetSaiMClkClockSource(IOMUXC_GPR, kIOMUXC_GPR_SAI2MClk3Sel, 0);
    IOMUXC_EnableMode(IOMUXC_GPR, kIOMUXC_GPR_SAI2MClkOutputDir, true);
  }
  else {
    return false;
  }
  return true;
}

} // namespace teensy41::audio
