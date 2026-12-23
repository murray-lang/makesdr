#include <tinyusb/host/usb_host.h>
#include <tinyusb/host/tusb.h>

#include "board.h"
#include "fsl_clock.h"
#include "fsl_gpio.h"
#include "pin_mux.h"

// The ISR posts to a FreeRTOS queue, so this must be numerically >=
// configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (2). Below the audio DMA (3).
#define USB_HOST_IRQ_PRIORITY 6U

#define USB_CRYSTAL_HZ 24000000U

static void initPhy(void)
{
  // PLL7 (480 MHz) and USBPHY2, then the USB2 controller's bus clock.
  CLOCK_EnableUsbhs1PhyPllClock(kCLOCK_Usbphy480M, USB_CRYSTAL_HZ);
  CLOCK_EnableUsbhs1Clock(kCLOCK_Usb480M, USB_CRYSTAL_HZ);

  // Low speed devices (SoftRock), directly and behind a full speed hub.
  USBPHY2->CTRL_SET = USBPHY_CTRL_SET_ENUTMILEVEL2_MASK | USBPHY_CTRL_SET_ENUTMILEVEL3_MASK;
  USBPHY2->PWD = 0;

  // Transmitter trim: NXP's EVKB values, also used by TinyUSB's i.MX RT boards.
  uint32_t tx = USBPHY2->TX;
  tx &= ~(USBPHY_TX_D_CAL_MASK | USBPHY_TX_TXCAL45DM_MASK | USBPHY_TX_TXCAL45DP_MASK);
  tx |= USBPHY_TX_D_CAL(0x0C) | USBPHY_TX_TXCAL45DP(0x06) | USBPHY_TX_TXCAL45DM(0x06);
  USBPHY2->TX = tx;
}

bool USB_Host_Init(void)
{
  BOARD_InitUsbHostPins();
  const gpio_pin_config_t powerOn = { kGPIO_DigitalOutput, 1, kGPIO_NoIntmode };
  GPIO_PinInit(BOARD_USB_HOST_POWER_GPIO, BOARD_USB_HOST_POWER_GPIO_PIN, &powerOn);

  initPhy();

  // TinyUSB enables the interrupt but leaves its priority at 0, from which
  // FreeRTOS calls aren't allowed.
  NVIC_SetPriority(USB_OTG2_IRQn, USB_HOST_IRQ_PRIORITY);

  const tusb_rhport_init_t init = {
    .role = TUSB_ROLE_HOST,
    .speed = TUSB_SPEED_AUTO
  };
  return tusb_init(BOARD_TUH_RHPORT, &init);
}

void USB_OTG2_IRQHandler(void)
{
  tuh_int_handler(BOARD_TUH_RHPORT, true);
  SDK_ISR_EXIT_BARRIER;
}
