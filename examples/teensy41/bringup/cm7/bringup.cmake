cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 bring-up: FreeRTOS blink + heartbeat on the LPUART6 debug console
# (pins 0/1, 115200 8N1). Proves boot header, clocks, FreeRTOS and UART.
project(example-cm7-teensy41-bringup)

add_executable(example-cm7-teensy41-bringup
        ${CMAKE_CURRENT_LIST_DIR}/main.c
)

target_link_libraries(example-cm7-teensy41-bringup PRIVATE
        core-teensy41-board
        core-platform-freertos
)
target_link_options(example-cm7-teensy41-bringup PRIVATE
        -Wl,-Map=example-cm7-teensy41-bringup.map,--cref
        -Wl,--print-memory-usage
)

add_custom_command(TARGET example-cm7-teensy41-bringup POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:example-cm7-teensy41-bringup>
)

include(${CMAKE_SOURCE_DIR}/cmake/flash.cmake)
makesdr_add_teensy_flash_target(example-cm7-teensy41-bringup MCU TEENSY41)
