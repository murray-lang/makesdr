cmake_minimum_required(VERSION 4.1)

project(core-stm32h745i-third-party)

#add_subdirectory(liquid-dsp)
add_subdirectory(freertos)

if(CPU_CORE STREQUAL "cm7")
    add_subdirectory(lvgl)
endif()

add_subdirectory(tinyusb)

