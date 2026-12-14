cmake_minimum_required(VERSION 4.1)

project(radio-clients-stm32h745i)

set(FREERTOS_CLIENT_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/radio-clients/stm32h745i/RadioClient.h
)

add_library(radio-clients-stm32h745i INTERFACE ${FREERTOS_CLIENT_FILES})

target_include_directories(radio-clients-stm32h745i INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(FREERTOS_CLIENT_LIBS
        radio-clients-base
        core-freertos-transport-base
        radios-iq-single-rx-transport-stm32h745i-globals
)

# For debugging with BSP_LED_*()
if(CPU_CORE STREQUAL "cm7")
    list(APPEND FREERTOS_CLIENT_LIBS core-stm32h745i-drivers-bsp-disco-cm7)
elseif(CPU_CORE STREQUAL "cm4")
    list(APPEND FREERTOS_CLIENT_LIBS core-stm32h745i-drivers-bsp-disco-cm4)
endif()

target_link_libraries(radio-clients-stm32h745i INTERFACE
        ${FREERTOS_CLIENT_LIBS}
)

