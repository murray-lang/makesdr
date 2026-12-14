cmake_minimum_required(VERSION 4.1)

project(radio-clients-qt)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(radio-clients-qt STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/radio-clients/qt/QtRadioClient.h
        ${CMAKE_CURRENT_LIST_DIR}/include/radio-clients/qt/QtRadioClientT.h
        ${CMAKE_CURRENT_LIST_DIR}/src/QtRadioClient.cpp
)

# Enable automatic MOC processing
set_target_properties(radio-clients-qt PROPERTIES
        AUTOMOC ON
)

target_include_directories(radio-clients-qt PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(radio-clients-qt PUBLIC
        Qt6::Core
        radio-clients-base
        core-linux-transport-qt-base
        core-linux-transport-qt-settings
        core-linux-transport-qt-meta
        core-linux-transport-qt-metering
        core-linux-transport-qt-spectrum
        core-linux-transport-qt-updates
        core-linux-transport-qt-globals-meta
        core-linux-transport-qt-globals-metering
        core-linux-transport-qt-globals-spectrum
        core-linux-transport-qt-globals-updates
        settings-model-radio-polymorphic
        settings-model-radio-iq-common
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
