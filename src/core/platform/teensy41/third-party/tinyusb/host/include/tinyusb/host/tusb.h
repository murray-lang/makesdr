#pragma once

/*
 * Same include path on every board, so the shared FreeRTOS USB code doesn't
 * care which one it's on. CMake supplies CFG_TUSB_MCU and CFG_TUSB_CONFIG_FILE.
 * (tusb.h includes the usbh and class host APIs that tusb_config.h enables.)
 */
#include <tusb.h>
