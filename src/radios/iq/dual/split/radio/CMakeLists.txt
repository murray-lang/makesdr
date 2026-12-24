cmake_minimum_required(VERSION 4.1)

project(radios-iq-dual-split)

set(DUAL_SPLIT_RADIO_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/radios/iq/SplitBandDualIqRadio.h
        ${CMAKE_CURRENT_LIST_DIR}/src/SplitBandDualIqRadio.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/RadioControl.cpp
)

add_library(radios-iq-dual-split STATIC ${DUAL_SPLIT_RADIO_FILES})

target_include_directories(radios-iq-dual-split PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(DUAL_SPLIT_RADIO_LIBS
        radios-base
        radios-iq-dual-rxtx-iq
        settings-control-radio
        radios-iq-dual-split-settings
        radios-iq-dual-rxtx-iq
)

if(IS_QT)
    list(APPEND DUAL_SPLIT_RADIO_LIBS
            radios-iq-dual-split-settings
            radios-iq-dual-split-transport-qt
            core-linux-transport-qt
            core-linux-transport-qt-globals

    )
endif()

if(FRAMEWORK STREQUAL "teensy41")
    list(APPEND DUAL_SPLIT_RADIO_LIBS
            core-freertos-transport
            radios-iq-dual-split-transport-teensy41
    )
endif()

if(IS_LINUX)
    list(APPEND DUAL_SPLIT_RADIO_LIBS
            core-linux-thread
    )
else()
    list(APPEND DUAL_SPLIT_RADIO_LIBS
            core-freertos-thread
    )
endif()

target_link_libraries(radios-iq-dual-split PUBLIC
        ${DUAL_SPLIT_RADIO_LIBS}
)

if(FRAMEWORK STREQUAL "teensy41")
    # Settings are applied on this thread, including designing filters and talking to USB
    # devices. Below the I/Q thread (6), which then gets the filters' mutex when it needs it.
    target_compile_definitions(radios-iq-dual-split PUBLIC
            RADIO_TRANSPORT_STACK_SIZE=8192
            RADIO_TRANSPORT_PRIORITY=4
    )
endif()
