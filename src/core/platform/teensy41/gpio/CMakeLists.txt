cmake_minimum_required(VERSION 4.1)

# The Teensy's pins for the shared GPIO layer (core/common/gpio, core/platform/freertos/gpio).
# What each app setup's GpioInputs and GpioOutputs do for the STM32.
project(core-teensy41-gpio)

add_library(core-teensy41-gpio STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/gpio/GpioInputs.h
        ${CMAKE_CURRENT_LIST_DIR}/src/GpioInputs.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/GpioOutputs.cpp
)
target_include_directories(core-teensy41-gpio PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(core-teensy41-gpio PUBLIC
        core-gpio-base
        core-platform-freertos
        core-teensy41-board
        core-teensy41-time
)
