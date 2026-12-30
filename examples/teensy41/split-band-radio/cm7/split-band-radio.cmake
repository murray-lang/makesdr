cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 radio: the split band, dual pipeline radio of the Linux examples, with a FunCube
# Pro+ on the USB host port and one audio shield. Its client is an LVGL display and a console (LPUART6).
project(example-cm7-teensy41-split-band-radio)

add_executable(example-cm7-teensy41-split-band-radio
        ${CMAKE_CURRENT_LIST_DIR}/ConsoleClient.cpp
        ${CMAKE_CURRENT_LIST_DIR}/ConsoleClient.h
        ${CMAKE_CURRENT_LIST_DIR}/main.cpp
        ${CMAKE_CURRENT_LIST_DIR}/radioConfig.cpp
        ${CMAKE_CURRENT_LIST_DIR}/radioConfig.h
)

target_link_libraries(example-cm7-teensy41-split-band-radio PRIVATE
        radios-iq-dual-split
        radio-clients-teensy41
        settings-model-meta-band
        settings-model-meta-mode
        core-teensy41-board
        core-teensy41-diagnostics
        core-teensy41-gpio
        core-teensy41-lvgl
        ui-lvgl-radio-display
        core-platform-freertos
)
# LVGL's heap. The radio screen's peak is about 123 KB, 27 of them the waterfall's pixels.
target_compile_definitions(lvgl PUBLIC "LV_MEM_SIZE=(132*1024U)")

target_link_options(example-cm7-teensy41-split-band-radio PRIVATE
        -Wl,-Map=example-cm7-teensy41-split-band-radio.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-split-band-radio POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-split-band-radio>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-split-band-radio MCU TEENSY41)
