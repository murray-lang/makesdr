cmake_minimum_required(VERSION 4.1)

project(settings-control-hal-usb-softrock)

set(SOFTROCK_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/SoftRock/SoftRockT.h
)

set(SOFTROCK_LIBS
        config-struct
        settings-control-base
        settings-control-sink
        settings-model-radio-base
)

if (FRAMEWORK STREQUAL "linux")
    set(SOFTROCK_LIBS ${SOFTROCK_LIBS} core-linux-usb-host)
elseif(CPU_CORE STREQUAL "cm7")
    set(SOFTROCK_LIBS ${SOFTROCK_LIBS} core-freertos-usb-host)
elseif(CPU_CORE STREQUAL "cm4")
    set(SOFTROCK_LIBS ${SOFTROCK_LIBS} core-freertos-usb-host)
endif()

add_library(settings-control-hal-usb-softrock INTERFACE ${SOFTROCK_SOURCES})

target_include_directories(settings-control-hal-usb-softrock INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(settings-control-hal-usb-softrock INTERFACE ${SOFTROCK_LIBS})