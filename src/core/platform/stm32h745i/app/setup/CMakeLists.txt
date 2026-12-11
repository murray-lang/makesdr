cmake_minimum_required(VERSION 4.1)

project(core-stm32h745i-app-setup)

if(CPU_CORE STREQUAL "cm4")
    add_subdirectory(setup1/cm4)
    add_subdirectory(setup2/cm4)
    add_subdirectory(setup3/cm4)
endif()

if(CPU_CORE STREQUAL "cm7")
    add_subdirectory(setup1/cm7)
    add_subdirectory(setup3/cm7)
endif()