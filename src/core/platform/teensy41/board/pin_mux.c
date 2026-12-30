/*
 * Teensy 4.1 pin muxing, written by hand rather than with MCUXpresso Config
 * Tools. Teensy pin -> pad mapping is from the PJRC Teensy 4.1 schematic /
 * pin table.
 *
 * Pad control value 0x10B0 (the SDK examples' usual default):
 *   SRE=0 slow slew, DSE=110 R0/6, SPEED=10 100MHz, ODE=0, PKE=1, PUE=0 keeper,
 *   PUS=00, HYS=0.
 */
#include "pin_mux.h"
#include "fsl_common.h"
#include "fsl_iomuxc.h"

void BOARD_InitBootPins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    /* Pin 13: orange LED, GPIO2_IO03 (slow GPIO2, not the fast GPIO7 mirror). */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B0_03_GPIO2_IO03, 0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B0_03_GPIO2_IO03, 0x10B0U);

    /* Pin 1: TX1 = LPUART6_TX, pin 0: RX1 = LPUART6_RX. */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_02_LPUART6_TX, 0U);
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B0_03_LPUART6_RX, 0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_02_LPUART6_TX, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B0_03_LPUART6_RX, 0x10B0U);
}

/* SAI pads: same 0x10B0 as above. */
void BOARD_InitSai1Pins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    /* SAI1's clock pins on Teensy are the *receiver's* (RX_BCLK/RX_SYNC), so
     * the receiver is the clock master and the transmitter runs synchronous
     * to it. */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_09_SAI1_MCLK, 0U);     /* pin 23 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_11_SAI1_RX_BCLK, 0U);  /* pin 21 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_10_SAI1_RX_SYNC, 0U);  /* pin 20 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B1_01_SAI1_TX_DATA00, 0U);   /* pin 7 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B1_00_SAI1_RX_DATA00, 0U);   /* pin 8 */
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_09_SAI1_MCLK, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_11_SAI1_RX_BCLK, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_10_SAI1_RX_SYNC, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B1_01_SAI1_TX_DATA00, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B1_00_SAI1_RX_DATA00, 0x10B0U);
}

void BOARD_InitSai2Pins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    /* SAI2's clock pins are the transmitter's: TX is master, RX synchronous. */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_07_SAI2_MCLK, 0U);       /* pin 33 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_06_SAI2_TX_BCLK, 0U);    /* pin 4 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_05_SAI2_TX_SYNC, 0U);    /* pin 3 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_04_SAI2_TX_DATA, 0U);    /* pin 2 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_08_SAI2_RX_DATA, 0U);    /* pin 5 */
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_07_SAI2_MCLK, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_06_SAI2_TX_BCLK, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_05_SAI2_TX_SYNC, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_04_SAI2_TX_DATA, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_08_SAI2_RX_DATA, 0x10B0U);
}

/*
 * LPI2C1 pads: 0xD8B0 = open drain, 22k pull-up (the shield also has its own
 * pull-ups), keeper/pull enabled, 100MHz, R0/6. SION is set so the
 * peripheral can read back the open-drain line.
 */
void BOARD_InitCodecI2cPins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_00_LPI2C1_SCL, 1U);    /* pin 19 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_01_LPI2C1_SDA, 1U);    /* pin 18 */
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_00_LPI2C1_SCL, 0xD8B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_01_LPI2C1_SDA, 0xD8B0U);
}

void BOARD_InitUsbHostPins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    /* Enable of the host port's 5 V switch, GPIO3_IO26 (not a Teensy pin). Slow and
     * weak drive (DSE=1, SPEED=0), as in PJRC's USBHost_t36. */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_40_GPIO3_IO26, 0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_40_GPIO3_IO26, 0x0008U);
}

/* Shares pins 10-13 with the audio shield's SD card slot, which has to be empty. RST is one of
 * SAI2's pins, so the display rules out a second, wired audio shield. */
void BOARD_InitDisplayPins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    IOMUXC_SetPinMux(IOMUXC_GPIO_B0_03_LPSPI4_SCK, 0U);       /* pin 13 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B0_02_LPSPI4_SDO, 0U);       /* pin 11 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B0_01_LPSPI4_SDI, 0U);       /* pin 12 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B0_00_GPIO2_IO00, 0U);       /* pin 10: CS */
    IOMUXC_SetPinMux(IOMUXC_GPIO_B0_11_GPIO2_IO11, 0U);       /* pin 9: D/C */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_04_GPIO4_IO04, 0U);      /* pin 2: RST */
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B0_03_LPSPI4_SCK, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B0_02_LPSPI4_SDO, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B0_01_LPSPI4_SDI, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B0_00_GPIO2_IO00, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_B0_11_GPIO2_IO11, 0x10B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_04_GPIO4_IO04, 0x10B0U);
}

/* As 0x10B0 but without the keeper (PKE=0), which would pull on the voltages being measured. */
void BOARD_InitTouchPins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_07_GPIO1_IO23, 0U);    /* pin 16 (A2): Y+, ADC1_IN12 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_06_GPIO1_IO22, 0U);    /* pin 17 (A3): X-, ADC1_IN11 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_06_GPIO4_IO06, 0U);      /* pin 4: X+ */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_08_GPIO4_IO08, 0U);      /* pin 5: Y- */
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_07_GPIO1_IO23, 0x00B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_06_GPIO1_IO22, 0x00B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_06_GPIO4_IO06, 0x00B0U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_08_GPIO4_IO08, 0x00B0U);
}

/* 0x1F000: 22k pull-up (PKE=1, PUE=1, PUS=11) and hysteresis (HYS=1), for switches to ground. */
void BOARD_InitDigitalInputPins(void)
{
    CLOCK_EnableClock(kCLOCK_Iomuxc);

    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_14_GPIO1_IO30, 0U);    /* pin 26 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_AD_B1_15_GPIO1_IO31, 0U);    /* pin 27 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_32_GPIO3_IO18, 0U);      /* pin 28 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_31_GPIO4_IO31, 0U);      /* pin 29 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_37_GPIO3_IO23, 0U);      /* pin 30 */
    IOMUXC_SetPinMux(IOMUXC_GPIO_EMC_36_GPIO3_IO22, 0U);      /* pin 31 */
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_14_GPIO1_IO30, 0x1F000U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_AD_B1_15_GPIO1_IO31, 0x1F000U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_32_GPIO3_IO18, 0x1F000U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_31_GPIO4_IO31, 0x1F000U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_37_GPIO3_IO23, 0x1F000U);
    IOMUXC_SetPinConfig(IOMUXC_GPIO_EMC_36_GPIO3_IO22, 0x1F000U);
}
