cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 board support: what MCUXpresso Config Tools / an SDK board package
# would normally provide, written by hand. Clocks are the EVKB-MIMXRT1060's
# (same SoC, same 24 MHz crystal); the FlexSPI config block is PJRC's.
project(core-teensy41-board)

# Header-only view, so SDK sources that include board.h don't pull in board code.
add_library(core-teensy41-board-headers INTERFACE)
target_include_directories(core-teensy41-board-headers INTERFACE ${CMAKE_CURRENT_LIST_DIR})
target_link_libraries(core-teensy41-board-headers INTERFACE core-teensy41-nxp)

# FlexSPI NOR config block: like the IVT, unreferenced, so it must be an object.
add_library(core-teensy41-board-fcb OBJECT ${CMAKE_CURRENT_LIST_DIR}/teensy41_flexspi_nor_config.c)

add_library(core-teensy41-board STATIC
        ${CMAKE_CURRENT_LIST_DIR}/board.c
        ${CMAKE_CURRENT_LIST_DIR}/board.h
        ${CMAKE_CURRENT_LIST_DIR}/clock_config.c
        ${CMAKE_CURRENT_LIST_DIR}/clock_config.h
        ${CMAKE_CURRENT_LIST_DIR}/pin_mux.c
        ${CMAKE_CURRENT_LIST_DIR}/pin_mux.h
)

set(TEENSY41_LINKER_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/MIMXRT1062_teensy41_flexspi_nor.ld)

target_link_libraries(core-teensy41-board PUBLIC
        core-teensy41-board-headers
        core-teensy41-nxp
        # Boot image pieces go straight onto every consumer's link line.
        $<TARGET_OBJECTS:core-teensy41-nxp-boot>
        $<TARGET_OBJECTS:core-teensy41-board-fcb>
)

target_link_options(core-teensy41-board INTERFACE
        -T${TEENSY41_LINKER_SCRIPT}
        # The SDK startup hands over to newlib's _start (so C++ constructors
        # run), which needs the usual syscall stubs.
        --specs=nosys.specs
)
set_property(TARGET core-teensy41-board APPEND PROPERTY INTERFACE_LINK_DEPENDS ${TEENSY41_LINKER_SCRIPT})
