cmake_minimum_required(VERSION 4.1)

project(core-teensy41-iq-source)

add_library(core-teensy41-iq-source STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/source/IqSourceFactory.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/source/IqSourceVariant.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/source/ShieldIqSource.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/source/UsbAudioIqSource.h
        ${CMAKE_CURRENT_LIST_DIR}/src/IqSourceFactory.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/ShieldIqSource.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/UsbAudioIqSource.cpp
)

target_include_directories(core-teensy41-iq-source PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-teensy41-iq-source PUBLIC
        core-common-iq-base
        core-freertos-thread
        core-freertos-usb-host
        core-teensy41-audio
        etl::etl
)
