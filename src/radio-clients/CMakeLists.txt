cmake_minimum_required(VERSION 4.1)

add_subdirectory(base)

if(IS_QT)
    add_subdirectory(qt)
elseif(FRAMEWORK STREQUAL "stm32h745i")
    add_subdirectory(stm32h745i)
elseif(FRAMEWORK STREQUAL "teensy41")
    add_subdirectory(teensy41)
endif()
