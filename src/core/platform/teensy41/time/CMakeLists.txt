cmake_minimum_required(VERSION 4.1)

project(core-teensy41-time)

add_library(core-teensy41-time STATIC ${CMAKE_CURRENT_LIST_DIR}/src/Timestamp.cpp)

target_link_libraries(core-teensy41-time PUBLIC
        core-common-time
        core-platform-freertos
)
