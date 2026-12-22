cmake_minimum_required(VERSION 4.1)

project(core-common-storage-record)

add_library(core-common-storage-record STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/storage/record/FramedRecord.h
        ${CMAKE_CURRENT_LIST_DIR}/src/FramedRecord.cpp
)
target_include_directories(core-common-storage-record PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
