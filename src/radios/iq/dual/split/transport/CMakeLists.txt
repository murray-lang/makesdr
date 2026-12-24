cmake_minimum_required(VERSION 4.1)

if(IS_QT)
    add_subdirectory(qt)
endif()
if(FRAMEWORK STREQUAL "teensy41")
    add_subdirectory(teensy41)
endif()
