cmake_minimum_required(VERSION 4.1)

# Teensy 4.1 audio: SGTL5000 codecs (PJRC audio shields) on SAI1/SAI2 with
# circular eDMA, clocked from the audio PLL.
project(core-teensy41-audio)

add_library(core-teensy41-audio STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/audio/AudioClocks.h
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/audio/AudioShield.h
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/audio/SaiDuplex.h
        ${CMAKE_CURRENT_LIST_DIR}/include/teensy41/audio/Sgtl5000.h
        ${CMAKE_CURRENT_LIST_DIR}/src/AudioClocks.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/AudioShield.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SaiDuplex.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/Sgtl5000.cpp
)
target_include_directories(core-teensy41-audio PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include)
target_link_libraries(core-teensy41-audio PUBLIC
        core-teensy41-nxp
        core-teensy41-board   # clock_config.h (LPI2C clock), BOARD_InitDma()
)
