cmake_minimum_required(VERSION 4.1)

project(core-freertos)

# Tell ETL to use FreeRTOS mutex implementation for this platform
add_compile_definitions(ETL_TARGET_OS_FREERTOS=1)

add_subdirectory(gpio)
add_subdirectory(third-party)
add_subdirectory(thread)
add_subdirectory(transport)
# usb/host sources include the STM32H745I-DISCO BSP and H7 HAL directly.
if(FRAMEWORK STREQUAL "stm32h745i")
    add_subdirectory(usb)
endif()
