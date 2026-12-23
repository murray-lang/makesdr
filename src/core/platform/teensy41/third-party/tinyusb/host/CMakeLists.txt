cmake_minimum_required(VERSION 4.1)

# TinyUSB host on the Teensy 4.1's second USB controller (USB2, the host port
# pads), leaving USB1 (the micro-B connector) to PJRC's bootloader.
project(core-teensy41-tinyusb-host)

add_subdirectory(${TINYUSB_DIR} ${CMAKE_BINARY_DIR}/tinyusb-host)

add_library(core-teensy41-tinyusb-host STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/tinyusb/host/hid_host.h
        ${CMAKE_CURRENT_LIST_DIR}/include/tinyusb/host/tusb.h
        ${CMAKE_CURRENT_LIST_DIR}/include/tinyusb/host/tusb_config.h
        ${CMAKE_CURRENT_LIST_DIR}/include/tinyusb/host/usb_host.h
        ${CMAKE_CURRENT_LIST_DIR}/include/tinyusb/host/usbh.h

        ${CMAKE_CURRENT_LIST_DIR}/src/usb_host.c

        # Host controller driver: the i.MX RT's ChipIdea core is EHCI in host mode
        ${TINYUSB_DIR}/portable/chipidea/ci_hs/hcd_ci_hs.c
        ${TINYUSB_DIR}/portable/ehci/ehci.c
)
tinyusb_target_add(core-teensy41-tinyusb-host)

target_include_directories(core-teensy41-tinyusb-host PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_compile_definitions(core-teensy41-tinyusb-host PUBLIC
        CFG_TUSB_MCU=OPT_MCU_MIMXRT1XXX
        CFG_TUSB_CONFIG_FILE="tinyusb/host/tusb_config.h"
)
target_link_libraries(core-teensy41-tinyusb-host PUBLIC
        core-teensy41-cm7-freertos
        core-teensy41-board
        core-teensy41-nxp
)

# Board-neutral name used by the shared src/core/platform/freertos layer.
add_library(core-platform-tinyusb-host ALIAS core-teensy41-tinyusb-host)
