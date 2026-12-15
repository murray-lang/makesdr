cmake_minimum_required(VERSION 4.1)

project(radios-iq-single-rx-transport-qt)

set(QT_TRANSPORT_GLOBALS_IQ_SINGLE_RX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtSingleIqRxRings.h
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtSingleIqRxRings.cpp
)

add_library(radios-iq-single-rx-transport-qt STATIC ${QT_TRANSPORT_GLOBALS_IQ_SINGLE_RX_FILES})

target_include_directories(radios-iq-single-rx-transport-qt PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
)
target_link_libraries(radios-iq-single-rx-transport-qt PUBLIC
        core-linux-transport-qt
        radios-iq-single-rx-settings
)
