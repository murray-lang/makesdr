/*
 * Teensy 4.1 board definitions for the MCUXpresso SDK.
 * Modelled on the SDK's evkbmimxrt1060 board.h, cut down to what Teensy has.
 */
#ifndef TEENSY41_BOARD_H
#define TEENSY41_BOARD_H

#include "clock_config.h"
#include "fsl_common.h"
#include "fsl_gpio.h"

#define BOARD_NAME "TEENSY41"

/* Debug console: LPUART6 on Teensy pins 0 (RX1) and 1 (TX1). */
#define BOARD_DEBUG_UART_TYPE     kSerialPort_Uart
#define BOARD_DEBUG_UART_BASEADDR (uint32_t) LPUART6
#define BOARD_DEBUG_UART_INSTANCE 6U
#define BOARD_DEBUG_UART_CLK_FREQ BOARD_DebugConsoleSrcFreq()
#define BOARD_DEBUG_UART_BAUDRATE (115200U)

/* Orange LED on Teensy pin 13: GPIO_B0_03 -> GPIO2_IO03, active high. Pin 13 is also the
   display's SPI clock: after BOARD_InitDisplayPins() the LED only follows that. */
#define BOARD_USER_LED_GPIO     GPIO2
#define BOARD_USER_LED_GPIO_PIN 3U

/* USB host port 5 V switch enable: GPIO_EMC_40 -> GPIO3_IO26, active high. */
#define BOARD_USB_HOST_POWER_GPIO     GPIO3
#define BOARD_USB_HOST_POWER_GPIO_PIN 26U

/* W25Q64JV, 8 MB. Used by the SDK's IVT boot data (fsl_flexspi_nor_boot.h). */
#define BOARD_FLASH_SIZE (0x800000U)

/* Puts a big zero-initialised variable in OCRAM rather than the (small) DTCM. Not for DMA
   buffers: OCRAM is cached. */
#define BOARD_OCRAM_BSS __attribute__((section(".bss.ocram")))

#if defined(__cplusplus)
extern "C" {
#endif

uint32_t BOARD_DebugConsoleSrcFreq(void);
void BOARD_InitDebugConsole(void);
void BOARD_ConfigMPU(void);
void BOARD_InitHardware(void);
/* Sets up the eDMA controller and its request mux the first time it's called. Every user of DMA
   calls it, as repeating the SDK's EDMA_Init() would stop the others' transfers. */
void BOARD_InitDma(void);

static inline void BOARD_LedWrite(uint8_t on)
{
    GPIO_PinWrite(BOARD_USER_LED_GPIO, BOARD_USER_LED_GPIO_PIN, on);
}

static inline void BOARD_LedToggle(void)
{
    GPIO_PortToggle(BOARD_USER_LED_GPIO, 1U << BOARD_USER_LED_GPIO_PIN);
}

#if defined(__cplusplus)
}
#endif

#endif /* TEENSY41_BOARD_H */
