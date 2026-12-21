cmake_minimum_required(VERSION 4.1)

project(settings-control)

# Core control: interfaces (SettingsControlBase, SettingsControlSinkT, SettingsControlSourceT, PttSink)
# and the source-agnostic input binding table (binding/). Kept separate from settings-control-radio, which
# composes the concrete sinks/sources and is
# therefore depended upon by nothing below it (avoids a dependency cycle).
set(SETTINGS_CONTROL_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/PttSink.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/SettingsControlBase.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/SettingsControlSinkT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/SettingsControlSourceT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/binding/FieldBindingPair.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/binding/FieldBindingContexts.h
        ${CMAKE_CURRENT_LIST_DIR}/src/FieldBindingPair.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/FieldBindingContexts.cpp
)

add_library(settings-control STATIC ${SETTINGS_CONTROL_SOURCES})

target_include_directories(settings-control PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(settings-control PUBLIC
        config-struct
        settings-model-update-base
        settings-model-radio-base
        etl
)

add_subdirectory(digital)
add_subdirectory(usb)
add_subdirectory(radio)
if (FRAMEWORK STREQUAL "linux")
#    add_subdirectory(websocket)
endif()
