cmake_minimum_required(VERSION 4.1)

project(radio-clients-teensy41)

add_library(radio-clients-teensy41 INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/include/radio-clients/teensy41/SplitBandRadioClient.h
)
target_include_directories(radio-clients-teensy41 INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(radio-clients-teensy41 INTERFACE
        radio-clients-base
        core-freertos-transport
        radios-iq-dual-split-transport-teensy41
)
