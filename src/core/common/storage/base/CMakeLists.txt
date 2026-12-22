cmake_minimum_required(VERSION 4.1)

project(core-common-storage-base)

add_library(core-common-storage-base INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/include/storage/FileStore.h
)
target_include_directories(core-common-storage-base INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)
