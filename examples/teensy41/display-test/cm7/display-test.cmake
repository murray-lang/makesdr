cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 display hardware test: LVGL on an ILI9341 (SPI) with a resistive touch panel.
# Keys and results on the LPUART6 console; see main.cpp.
project(example-cm7-teensy41-display-test)

add_executable(example-cm7-teensy41-display-test
        ${CMAKE_CURRENT_LIST_DIR}/main.cpp
)

target_link_libraries(example-cm7-teensy41-display-test PRIVATE
        core-teensy41-board
        core-teensy41-diagnostics
        core-teensy41-lvgl
        core-platform-freertos
)
target_link_options(example-cm7-teensy41-display-test PRIVATE
        -Wl,-Map=example-cm7-teensy41-display-test.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-display-test POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-display-test>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-display-test MCU TEENSY41)
