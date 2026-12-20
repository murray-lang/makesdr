#include "teensy41/audio/Sgtl5000.h"

#include "clock_config.h"
#include "fsl_codec_i2c.h"
#include "fsl_common.h"

// Register writes in enable() follow PJRC's Teensy Audio Library
// (control_sgtl5000.cpp, AudioControlSGTL5000::enable(), I2S slave path),
// Copyright (c) 2014 Paul Stoffregen, PJRC.COM, LLC, MIT licence; with the
// clock and data format set per sample rate here instead of fixed 44.1k/16-bit.
// Register addresses and bit meanings: SGTL5000 datasheet (and fsl_sgtl5000.h).

namespace teensy41::audio {

namespace {
// CHIP_ANA_CTRL bits
constexpr uint16_t ANA_CTRL_MUTE_HP = 1U << 4;
constexpr uint16_t ANA_CTRL_MUTE_LO = 1U << 8;
} // namespace

Sgtl5000::Sgtl5000(uint8_t i2cAddress, uint32_t lpi2cInstance)
  : m_lpi2cInstance(lpi2cInstance)
{
  m_config.slaveAddress = i2cAddress;
  m_config.i2cConfig.codecI2CInstance = lpi2cInstance;
  m_config.i2cConfig.codecI2CSourceClock = BOARD_BOOTCLOCKRUN_LPI2C_CLK_ROOT;
  m_config.master_slave = false;
  m_config.bus = kSGTL_BusI2S;
  m_handle.config = &m_config;
}

status_t
Sgtl5000::probe(uint16_t* pChipId)
{
  if (!m_i2cReady) {
    if (CODEC_I2C_Init(m_handle.i2cHandle, m_lpi2cInstance, SGTL_I2C_BITRATE,
                       m_config.i2cConfig.codecI2CSourceClock) != kStatus_Success) {
      return kStatus_Fail;
    }
    m_i2cReady = true;
  }
  uint16_t id = 0;
  status_t status = read(CHIP_ID, &id);
  if (pChipId != nullptr) {
    *pChipId = id;
  }
  if (status != kStatus_Success) {
    return status;
  }
  // PARTID is the upper byte (0xA0); the lower byte is the silicon revision.
  return ((id & 0xFF00U) == 0xA000U) ? kStatus_Success : kStatus_Fail;
}

status_t
Sgtl5000::clockControlFor(uint32_t sampleRate, uint32_t mclkHz, uint16_t* pValue)
{
  // CHIP_CLK_CTRL: RATE_MODE [5:4] (Fs = SYS_FS / 1,2,4,6),
  // SYS_FS [3:2] (32k, 44.1k, 48k, 96k), MCLK_FREQ [1:0] (256/384/512 x SYS_FS).
  // MCLK_FREQ is relative to SYS_FS, not to the divided-down rate.
  uint16_t sysFsBits = 0;
  uint16_t rateModeBits = 0;
  uint32_t sysFs = 0;
  switch (sampleRate) {
    case 96000: sysFs = 96000; sysFsBits = 3; rateModeBits = 0; break;
    case 48000: sysFs = 48000; sysFsBits = 2; rateModeBits = 0; break;
    case 44100: sysFs = 44100; sysFsBits = 1; rateModeBits = 0; break;
    case 32000: sysFs = 32000; sysFsBits = 0; rateModeBits = 0; break;
    case 24000: sysFs = 48000; sysFsBits = 2; rateModeBits = 1; break;
    case 12000: sysFs = 48000; sysFsBits = 2; rateModeBits = 2; break;
    case 16000: sysFs = 32000; sysFsBits = 0; rateModeBits = 1; break;
    case 8000:  sysFs = 32000; sysFsBits = 0; rateModeBits = 2; break;
    default: return kStatus_InvalidArgument;
  }
  uint16_t mclkBits = 0;
  if (mclkHz == sysFs * 256U) {
    mclkBits = 0;
  }
  else if (mclkHz == sysFs * 384U) {
    mclkBits = 1;
  }
  else if (mclkHz == sysFs * 512U) {
    mclkBits = 2;
  }
  else {
    return kStatus_InvalidArgument;
  }
  *pValue = static_cast<uint16_t>((rateModeBits << 4) | (sysFsBits << 2) | mclkBits);
  return kStatus_Success;
}

status_t
Sgtl5000::enable(uint32_t sampleRate, uint32_t mclkHz)
{
  uint16_t clkCtrl = 0;
  if (clockControlFor(sampleRate, mclkHz, &clkCtrl) != kStatus_Success) {
    return kStatus_InvalidArgument;
  }
  m_config.format.sampleRate = sampleRate;
  m_config.format.mclk_HZ = mclkHz;
  m_config.format.bitWidth = 24;

  status_t status = probe();
  if (status != kStatus_Success) {
    return status;
  }

  // Analogue power-up, PJRC shield arrangement.
  if (write(CHIP_ANA_POWER, 0x4060) != kStatus_Success) { // VDDD externally driven at 1.8 V
    return kStatus_Fail;
  }
  write(CHIP_LINREG_CTRL, 0x006C);   // VDDA and VDDIO both above 3.1 V
  write(CHIP_REF_CTRL, 0x01F2);      // VAG = 1.575 V, normal ramp, +12.5% bias current
  write(CHIP_LINE_OUT_CTRL, 0x0F22); // LO_VAGCNTRL = 1.65 V, OUT_CURRENT = 0.54 mA
  write(CHIP_SHORT_CTRL, 0x4446);    // allow up to 125 mA
  write(CHIP_ANA_CTRL, 0x0137);      // zero-cross detectors on, outputs muted
  write(CHIP_ANA_POWER, 0x40FF);     // power up line out, headphone, ADC, DAC
  write(CHIP_DIG_POWER, 0x0073);     // power up I2S in/out, DAC, ADC (DAP off)
  SDK_DelayAtLeastUs(400000U, SystemCoreClock); // let VAG ramp
  write(CHIP_LINE_OUT_VOL, 0x1D1D);  // ~1.3 Vpp line out

  // Clocking and data format.
  write(CHIP_CLK_CTRL, clkCtrl);
  write(CHIP_I2S_CTRL, 0x0010);      // slave, SCLK = 64 x Fs, 24-bit data, I2S format

  // Routing and levels.
  write(CHIP_SSS_CTRL, 0x0010);      // ADC -> I2S out, I2S in -> DAC
  write(CHIP_ADCDAC_CTRL, 0x0000);   // DAC unmuted
  write(CHIP_DAC_VOL, 0x3C3C);       // DAC digital gain 0 dB
  write(CHIP_ANA_HP_CTRL, 0x7F7F);   // headphone at minimum
  return write(CHIP_ANA_CTRL, 0x0036); // ADC <- LINE_IN, HP <- DAC, ZCD on, HP muted, LO unmuted
}

status_t
Sgtl5000::setLineInLevel(uint8_t left, uint8_t right)
{
  left = (left > 15) ? 15 : left;
  right = (right > 15) ? 15 : right;
  // CHIP_ANA_ADC_CTRL: ADC_VOL_RIGHT [7:4], ADC_VOL_LEFT [3:0]
  return write(CHIP_ANA_ADC_CTRL, static_cast<uint16_t>((right << 4) | left));
}

status_t
Sgtl5000::setHeadphoneAttenuation(uint8_t left, uint8_t right)
{
  left &= 0x7F;
  right &= 0x7F;
  // CHIP_ANA_HP_CTRL: HP_VOL_RIGHT [14:8], HP_VOL_LEFT [6:0]
  return write(CHIP_ANA_HP_CTRL, static_cast<uint16_t>((right << 8) | left));
}

status_t
Sgtl5000::muteHeadphone(bool mute)
{
  return modify(CHIP_ANA_CTRL, ANA_CTRL_MUTE_HP, mute ? ANA_CTRL_MUTE_HP : 0);
}

status_t
Sgtl5000::muteLineOut(bool mute)
{
  return modify(CHIP_ANA_CTRL, ANA_CTRL_MUTE_LO, mute ? ANA_CTRL_MUTE_LO : 0);
}

status_t
Sgtl5000::write(uint16_t reg, uint16_t value)
{
  return SGTL_WriteReg(&m_handle, reg, value);
}

status_t
Sgtl5000::read(uint16_t reg, uint16_t* pValue)
{
  return SGTL_ReadReg(&m_handle, reg, pValue);
}

status_t
Sgtl5000::modify(uint16_t reg, uint16_t clearMask, uint16_t setBits)
{
  uint16_t value = 0;
  status_t status = read(reg, &value);
  if (status != kStatus_Success) {
    return status;
  }
  return write(reg, static_cast<uint16_t>((value & ~clearMask) | setBits));
}

} // namespace teensy41::audio
