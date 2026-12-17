cmake_minimum_required(VERSION 4.1)

project(core-platform)

if(FRAMEWORK STREQUAL "stm32h745i")
    add_subdirectory(freertos)
    add_subdirectory(stm32h745i)
elseif(FRAMEWORK STREQUAL "teensy41")
    add_subdirectory(freertos)
    add_subdirectory(teensy41)
elseif(FRAMEWORK STREQUAL "linux")
    add_subdirectory(linux)
endif()