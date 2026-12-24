cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 receiver test: FunCube Pro+ (USB) or SoftRock (audio shield) I/Q through
# to an audio shield.
# LPUART6 console; see main.cpp for keys.
project(example-cm7-teensy41-iq-rx-test)

add_executable(example-cm7-teensy41-iq-rx-test
        ${CMAKE_CURRENT_LIST_DIR}/main.cpp
)

target_link_libraries(example-cm7-teensy41-iq-rx-test PRIVATE
        radios-iq-single-rx-iq
        radios-iq-single-rx-settings
        settings-control-usb
        settings-model-meta-band
        settings-model-meta-mode
        core-teensy41-board
        core-teensy41-diagnostics
        core-platform-freertos
)
target_link_options(example-cm7-teensy41-iq-rx-test PRIVATE
        -Wl,-Map=example-cm7-teensy41-iq-rx-test.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-iq-rx-test POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-iq-rx-test>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-iq-rx-test MCU TEENSY41)
