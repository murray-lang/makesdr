cmake_minimum_required(VERSION 4.1)

project(core-stm32h745i-client)

set(FREERTOS_CLIENT_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/stm32h745i/client/RadioClient.h
)

add_library(core-stm32h745i-client INTERFACE ${FREERTOS_CLIENT_FILES})

target_include_directories(core-stm32h745i-client INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(FREERTOS_CLIENT_LIBS
        core-common-client
        core-freertos-transport-base
        radios-iq-single-rx-transport-stm32h745i-globals
)

# For debugging with BSP_LED_*()
if(CPU_CORE STREQUAL "cm7")
    list(APPEND FREERTOS_CLIENT_LIBS core-stm32h745i-drivers-bsp-disco-cm7)
elseif(CPU_CORE STREQUAL "cm4")
    list(APPEND FREERTOS_CLIENT_LIBS core-stm32h745i-drivers-bsp-disco-cm4)
endif()

target_link_libraries(core-stm32h745i-client INTERFACE
        ${FREERTOS_CLIENT_LIBS}
)

