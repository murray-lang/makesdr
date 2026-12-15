cmake_minimum_required(VERSION 4.1)

if(IS_QT)
    add_subdirectory(qt)
endif()
if(FRAMEWORK STREQUAL "stm32h745i")
    add_subdirectory(stm32h745i)
endif()
