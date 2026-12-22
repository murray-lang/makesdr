cmake_minimum_required(VERSION 4.1)

project(core-common-storage-fatfs)

# Header-only: lets a platform's storage library see Storage_PlatformLink()'s
# declaration without depending on the store itself.
add_library(core-common-storage-fatfs-platform INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/include/storage/FatFsPlatform.h
)
target_include_directories(core-common-storage-fatfs-platform INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)

add_library(core-common-storage-fatfs STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/storage/FatFsFileStore.h
        ${CMAKE_CURRENT_LIST_DIR}/include/storage/FatFsStorage.h
        ${CMAKE_CURRENT_LIST_DIR}/src/FatFsStorage.cpp
)
target_include_directories(core-common-storage-fatfs PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)

target_link_libraries(core-common-storage-fatfs PUBLIC
        core-common-storage-base
        core-common-storage-fatfs-platform
        core-freertos-thread
        core-platform-storage   # alias defined by the board's storage library (FatFs + disk driver)
)
