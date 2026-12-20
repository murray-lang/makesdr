#pragma once

#include <cstdint>

#include "fsl_device_registers.h"

namespace teensy41::audio {

/**
 * The audio PLL (PLL4) runs at 786.432 MHz = 24 MHz x (32 + 96/125). Every
 * 48 kHz-family MCLK used here divides it exactly, e.g.
 *   256 x 96 kHz = 24.576 MHz  (/32)
 *   256 x 48 kHz = 12.288 MHz  (/64)
 * Both SAIs take their clock root from it, so their sample rates are
 * independent but locked together (no drift between them).
 */
constexpr uint32_t AUDIO_PLL_HZ = 786432000U;

/** Starts the audio PLL. Safe to call more than once. */
void initAudioPll();

/**
 * Points SAI1 or SAI2's clock root at the audio PLL, divided down to mclkHz,
 * and drives that clock out on the SAI's MCLK pin.
 *
 * @return false if mclkHz isn't AUDIO_PLL_HZ / (pre x post) with pre 1..8 and
 *         post 1..64, or sai isn't SAI1/SAI2.
 */
bool configureSaiMclk(I2S_Type* sai, uint32_t mclkHz);

} // namespace teensy41::audio
