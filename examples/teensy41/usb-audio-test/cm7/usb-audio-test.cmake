cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 USB audio capture test: streams from a USB Audio 1.0 device (FunCube
# Pro+, 192 kHz) on the host port, checking for lost packets.
# LPUART6 console; see main.cpp for keys.
project(example-cm7-teensy41-usb-audio-test)

add_executable(example-cm7-teensy41-usb-audio-test
        ${CMAKE_CURRENT_LIST_DIR}/main.cpp
)

target_link_libraries(example-cm7-teensy41-usb-audio-test PRIVATE
        core-freertos-usb-host
        core-teensy41-board
        core-platform-freertos
)
target_link_options(example-cm7-teensy41-usb-audio-test PRIVATE
        -Wl,-Map=example-cm7-teensy41-usb-audio-test.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-usb-audio-test POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-usb-audio-test>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-usb-audio-test MCU TEENSY41)
