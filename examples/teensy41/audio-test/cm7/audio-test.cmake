cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 audio hardware test: IQ shield on SAI1 @ 96 kHz (plugged on),
# speaker/mic shield on SAI2 @ 24 kHz (wired, optional). Levels and frame
# rates on the LPUART6 console; see main.cpp for keys.
project(example-cm7-teensy41-audio-test)

add_executable(example-cm7-teensy41-audio-test
        ${CMAKE_CURRENT_LIST_DIR}/main.cpp
)

target_link_libraries(example-cm7-teensy41-audio-test PRIVATE
        core-teensy41-audio
        core-teensy41-board
        core-platform-freertos
)
target_link_options(example-cm7-teensy41-audio-test PRIVATE
        -Wl,-Map=example-cm7-teensy41-audio-test.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-audio-test POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-audio-test>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-audio-test MCU TEENSY41)
