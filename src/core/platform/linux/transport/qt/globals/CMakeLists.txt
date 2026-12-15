cmake_minimum_required(VERSION 4.1)

project(core-linux-transport-qt-globals)

find_package(Qt6 REQUIRED COMPONENTS Core)

# Global ring instances shared by every Qt radio/client. Each ring lives in its
# own translation unit, so the linker only pulls in the rings an executable
# actually references. Keep it that way: don't merge these .cpp files.
set(QT_TRANSPORT_GLOBALS_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtIqRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtMetaRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtRxMeteringRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtSpectrumRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/globalQtUpdateRings.h
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtIqRings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtMetaRings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtRxMeteringRings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtSpectrumRings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/globalQtUpdateRings.cpp
)

add_library(core-linux-transport-qt-globals STATIC ${QT_TRANSPORT_GLOBALS_FILES})

target_include_directories(core-linux-transport-qt-globals PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-linux-transport-qt-globals PUBLIC
        core-linux-transport-qt
        Qt6::Core
)
