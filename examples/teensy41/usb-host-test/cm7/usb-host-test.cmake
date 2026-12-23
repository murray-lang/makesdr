cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 USB host test: TinyUSB on the host port, reporting whatever is
# plugged in and talking to a SoftRock through the shared UsbHost class.
# LPUART6 console; see main.cpp for keys.
project(example-cm7-teensy41-usb-host-test)

add_executable(example-cm7-teensy41-usb-host-test
        ${CMAKE_CURRENT_LIST_DIR}/main.cpp
)

target_link_libraries(example-cm7-teensy41-usb-host-test PRIVATE
        core-freertos-usb-host
        core-teensy41-board
        core-platform-freertos
)
target_link_options(example-cm7-teensy41-usb-host-test PRIVATE
        -Wl,-Map=example-cm7-teensy41-usb-host-test.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-usb-host-test POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-usb-host-test>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-usb-host-test MCU TEENSY41)
