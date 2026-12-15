cmake_minimum_required(VERSION 4.1)

project(radios-iq-dual-rxtx-transport-qt)

set(QT_TRANSPORT_GLOBALS_IQ_DUAL_RXTX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtDualIqRxTxRings.h
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtDualIqRxTxRings.cpp
)

add_library(radios-iq-dual-rxtx-transport-qt STATIC ${QT_TRANSPORT_GLOBALS_IQ_DUAL_RXTX_FILES})

target_include_directories(radios-iq-dual-rxtx-transport-qt PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
)
target_link_libraries(radios-iq-dual-rxtx-transport-qt PUBLIC
        core-linux-transport-qt
        radios-iq-dual-rxtx-settings
)
