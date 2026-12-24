cmake_minimum_required(VERSION 4.1)

# The rings between a radio and its client, both tasks on the one core.
project(core-teensy41-transport)

add_library(core-teensy41-transport STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/teensy41/globalTeensy41Rings.h
        ${CMAKE_CURRENT_LIST_DIR}/src/globalTeensy41Rings.cpp
)
target_include_directories(core-teensy41-transport PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(core-teensy41-transport PUBLIC
        core-freertos-transport
        core-teensy41-board-headers
        settings-model-radio-base
        settings-model-radio-iq-common
)
