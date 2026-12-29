cmake_minimum_required(VERSION 4.1)

# LVGL for the Teensy 4.1 with an ILI9341 (320x240, SPI) and a resistive touch panel.
project(core-teensy41-lvgl)

set(TEENSY41_LVGL_INCLUDE_DIR ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/lvgl)

set(LV_BUILD_CONF_PATH "${TEENSY41_LVGL_INCLUDE_DIR}/lv_conf.h" CACHE PATH "Path to lv_conf.h" FORCE)
# LVGL's CMake doesn't read these from lv_conf.h
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "Build LVGL examples" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "Build LVGL demos" FORCE)

set(CONFIG_LV_USE_THORVG OFF CACHE BOOL "Enable ThorVG" FORCE)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "Use the internal version of ThorVG" FORCE)

add_compile_definitions(LV_CONF_INCLUDE_SIMPLE)
add_subdirectory(${LVGL_DIR} ${CMAKE_BINARY_DIR}/lvgl)

add_library(core-teensy41-lvgl STATIC
        ${TEENSY41_LVGL_INCLUDE_DIR}/LvglPort.h
        ${TEENSY41_LVGL_INCLUDE_DIR}/lv_conf.h
        src/LvglPort.cpp
)
target_include_directories(core-teensy41-lvgl PUBLIC
        include
        include/teensy41/lvgl   # lv_conf.h
        ${LVGL_DIR}
)
target_link_libraries(core-teensy41-lvgl PUBLIC
        core-platform-freertos
        core-teensy41-board
        core-teensy41-display
        lvgl
)
