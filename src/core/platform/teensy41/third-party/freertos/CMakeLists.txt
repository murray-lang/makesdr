cmake_minimum_required(VERSION 4.1)

project(core-teensy41-freertos)

# Upstream kernel with the stock Cortex-M4F port: the RT1062's M7 is newer than r0p1, so needs
# none of the ARM_CM7 r0p1 errata workarounds, and NXP's SDK uses this port too.
set(FREERTOS_PORT GCC_ARM_CM4F)

# FreeRTOS looks for this specific target to find FreeRTOSConfig.h
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config INTERFACE include)

set(FREERTOS_HEAP "4" CACHE STRING "" FORCE)

add_subdirectory(${FREERTOS_DIR} "${CMAKE_BINARY_DIR}/freertos-${BOARD}-${CPU_CORE}")

add_library(core-teensy41-cm7-freertos INTERFACE)
target_link_libraries(core-teensy41-cm7-freertos INTERFACE
        freertos_config
        freertos_kernel
)

# Board-neutral name used by the shared src/core/platform/freertos layer.
add_library(core-platform-freertos ALIAS core-teensy41-cm7-freertos)
