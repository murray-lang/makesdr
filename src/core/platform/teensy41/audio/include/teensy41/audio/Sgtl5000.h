#pragma once

#include <cstdint>

#include "fsl_sgtl5000.h"

namespace teensy41::audio {

/**
 * SGTL5000 on a PJRC Teensy audio shield (Rev D), as I2S slave of a Teensy SAI.
 *
 * Uses the SDK only for I2C register access: the SDK's SGTL_Init() assumes the
 * NXP EVK's power arrangement (internal VDDD regulator), whereas the PJRC shield
 * supplies VDDD at 1.8 V externally. enable() follows PJRC's known-good
 * sequence for this board instead.
 *
 * Audio format: I2S, 32-bit slots (BCLK = 64 x Fs), 24-bit data.
 *
 * Not thread-safe: two instances share LPI2C1, so configure codecs from one
 * thread (or serialise externally).
 */
class Sgtl5000
{
public:
  static constexpr uint8_t ADDRESS_DEFAULT = 0x0A;   ///< CTRL_ADR0_CS low (shield default)
  static constexpr uint8_t ADDRESS_ALTERNATE = 0x2A; ///< CTRL_ADR0_CS high (shield address pad)

  explicit Sgtl5000(uint8_t i2cAddress, uint32_t lpi2cInstance = 1);

  /** Brings up the I2C bus and reads CHIP_ID. kStatus_Success if the chip answered. */
  status_t probe(uint16_t* pChipId = nullptr);

  /**
   * Powers up and configures the codec as I2S slave at sampleRate with the
   * given MCLK. Signal routing: LINE_IN -> ADC -> I2S out, I2S in -> DAC ->
   * headphone and line out. The headphone output is left muted.
   *
   * Supported: 96k, 48k, 44.1k, 32k (with MCLK = 256/384/512 x that), and 24k,
   * 12k (48k / 2, / 4) and 16k, 8k (32k / 2, / 4), where MCLK is still a
   * multiple of the 48k or 32k base rate.
   */
  status_t enable(uint32_t sampleRate, uint32_t mclkHz);

  /** Line-in analogue gain, 0..15 in 1.5 dB steps (0 = 3.12 Vpp full scale). */
  status_t setLineInLevel(uint8_t left, uint8_t right);

  /**
   * Headphone attenuation, 0x00..0x7F in 0.5 dB steps: 0x00 = +12 dB,
   * 0x18 = 0 dB, 0x7F = -51.5 dB.
   */
  status_t setHeadphoneAttenuation(uint8_t left, uint8_t right);
  status_t muteHeadphone(bool mute);
  status_t muteLineOut(bool mute);

  uint8_t address() const { return m_config.slaveAddress; }

private:
  status_t write(uint16_t reg, uint16_t value);
  status_t read(uint16_t reg, uint16_t* pValue);
  status_t modify(uint16_t reg, uint16_t clearMask, uint16_t setBits);
  static status_t clockControlFor(uint32_t sampleRate, uint32_t mclkHz, uint16_t* pValue);

  sgtl_config_t m_config{};
  sgtl_handle_t m_handle{};
  uint32_t m_lpi2cInstance;
  bool m_i2cReady = false;
};

} // namespace teensy41::audio
