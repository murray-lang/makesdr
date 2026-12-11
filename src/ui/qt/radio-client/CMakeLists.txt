cmake_minimum_required(VERSION 4.1)

project(ui-qt-radio-client)

find_package(Qt6 REQUIRED COMPONENTS Core)

# QtRadioClientT is instantiated by the application for its radio's settings
# type, so the application links that type's settings rings.
add_library(ui-qt-radio-client STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/ui/qt/QtRadioClient.h
        ${CMAKE_CURRENT_LIST_DIR}/include/ui/qt/QtRadioClientT.h
        ${CMAKE_CURRENT_LIST_DIR}/src/QtRadioClient.cpp
)

# Enable automatic MOC processing
set_target_properties(ui-qt-radio-client PROPERTIES
        AUTOMOC ON
)

target_include_directories(ui-qt-radio-client PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(ui-qt-radio-client PUBLIC
        Qt6::Core
        core-common-client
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
