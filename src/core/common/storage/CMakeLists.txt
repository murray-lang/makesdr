cmake_minimum_required(VERSION 4.1)

project(core-common-storage)

add_subdirectory(base)
add_subdirectory(record)

# The FatFs store needs a platform that provides core-platform-storage (its disk
# driver and Storage_PlatformLink()). Add other platforms here as they gain one.
if(FRAMEWORK STREQUAL "stm32h745i")
    add_subdirectory(fatfs)
endif()
