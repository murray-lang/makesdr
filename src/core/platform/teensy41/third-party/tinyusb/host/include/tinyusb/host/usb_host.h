#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Powers the USB host port, starts its clocks and PHY, and initialises TinyUSB.
 * Something must then run tuh_task() (UsbHost::open() starts a thread for it).
 */
bool USB_Host_Init(void);

#ifdef __cplusplus
}
#endif
