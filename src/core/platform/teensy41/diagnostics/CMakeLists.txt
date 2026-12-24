cmake_minimum_required(VERSION 4.1)

# Console reports of crashes and hangs, and task statistics.
project(core-teensy41-diagnostics)

add_library(core-teensy41-diagnostics STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/diagnostics/Diagnostics.h
        ${CMAKE_CURRENT_LIST_DIR}/src/Diagnostics.cpp
)
target_include_directories(core-teensy41-diagnostics PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(core-teensy41-diagnostics PUBLIC
        core-platform-freertos
        core-teensy41-board
)
