cmake_minimum_required(VERSION 4.1)

# An SPI display on LPSPI4 with eDMA, and a bare resistive touch panel on the ADC. Neither
# knows about LVGL: see third-party/lvgl for that.
project(core-teensy41-display)

add_library(core-teensy41-display STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/display/DisplaySpi.h
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/display/ResistiveTouch.h
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/display/TouchCalibration.h
        ${CMAKE_CURRENT_LIST_DIR}/src/DisplaySpi.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/ResistiveTouch.cpp
)
target_include_directories(core-teensy41-display PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(core-teensy41-display PUBLIC
        core-platform-freertos
        core-teensy41-board
)
