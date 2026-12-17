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
