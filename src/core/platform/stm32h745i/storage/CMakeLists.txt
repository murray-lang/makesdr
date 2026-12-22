cmake_minimum_required(VERSION 4.1)

project(core-stm32h745i-storage)

# eMMC disk driver for FatFs, and the Storage_PlatformLink() that hands it to
# the common FatFs store (core-common-storage-fatfs).

set(LOCAL_INCLUDE_DIR include/stm32h745i/storage)

set(STM32_STORAGE_SOURCES
        ${LOCAL_INCLUDE_DIR}/mmc_diskio.h

        src/mmc_diskio.c
        src/storage_link.c
)

if(CPU_CORE STREQUAL "cm7" OR CPU_CORE STREQUAL "cm4")
    set(STORAGE_TARGET core-stm32h745i-storage-${CPU_CORE})

    add_library(${STORAGE_TARGET} STATIC ${STM32_STORAGE_SOURCES})

    target_include_directories(${STORAGE_TARGET} PUBLIC
            ${CMAKE_CURRENT_LIST_DIR}/include
    )

    target_link_libraries(${STORAGE_TARGET} PUBLIC
            core-common-storage-fatfs-platform
            core-stm32h745i-drivers-bsp-disco-${CPU_CORE}
            core-stm32h745i-fatfs-${CPU_CORE}
            core-stm32h745i-hsem-${CPU_CORE}
    )

    add_library(core-platform-storage ALIAS ${STORAGE_TARGET})
endif()
