cmake_minimum_required(VERSION 4.1)

project(core-stm32h745i-freertos)

if(CPU_CORE STREQUAL "cm7")
    set(FREERTOS_PORT GCC_ARM_CM7)
elseif (CPU_CORE STREQUAL "cm4")
    set(FREERTOS_PORT GCC_ARM_CM4F)
endif()

# FreeRTOS looks for this specific target to find FreeRTOSConfig.h
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config INTERFACE include)
if (CPU_CORE STREQUAL "cm4")
    # For the CPU load. Here, so that the kernel and its users all see the same configuration.
    target_compile_definitions(freertos_config INTERFACE FREERTOS_RUN_TIME_STATS)
endif()

#set(FREERTOS_HEAP "4" CACHE STRING "" FORCE)
# liquid-dsp probably needs heap_3.c because it might call realloc
set(FREERTOS_HEAP "3" CACHE STRING "" FORCE)

add_subdirectory(${FREERTOS_DIR} "${CMAKE_BINARY_DIR}/freertos-${BOARD}-${CPU_CORE}")

set(DUMMY_FILE dummy.c)

if(CPU_CORE STREQUAL "cm7")
    add_library(core-stm32h745i-cm7-freertos STATIC ${DUMMY_FILE})
    target_link_libraries(core-stm32h745i-cm7-freertos PUBLIC
            freertos_config
            freertos_kernel
    )
elseif(CPU_CORE STREQUAL "cm4")
    add_library(core-stm32h745i-cm4-freertos STATIC ${DUMMY_FILE})
    target_link_libraries(core-stm32h745i-cm4-freertos PUBLIC
            freertos_config
            freertos_kernel
    )
endif()

# Board-neutral name for the FreeRTOS kernel + config, used by the shared
# src/core/platform/freertos layer. Each FreeRTOS board defines this alias.
add_library(core-platform-freertos ALIAS core-stm32h745i-${CPU_CORE}-freertos)
