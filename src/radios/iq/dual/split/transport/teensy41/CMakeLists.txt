cmake_minimum_required(VERSION 4.1)

project(radios-iq-dual-split-transport-teensy41)

add_library(radios-iq-dual-split-transport-teensy41 STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/teensy41/globalTeensy41DualIqSplitRings.h
        ${CMAKE_CURRENT_LIST_DIR}/src/globalTeensy41DualIqSplitRings.cpp
)
target_include_directories(radios-iq-dual-split-transport-teensy41 PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(radios-iq-dual-split-transport-teensy41 PUBLIC
        core-teensy41-transport
        radios-iq-dual-split-settings
)
