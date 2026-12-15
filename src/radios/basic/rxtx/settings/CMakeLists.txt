cmake_minimum_required(VERSION 4.1)

project(radios-basic-rxtx-settings)

set(BASIC_RXTX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/basic/BasicRxTxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/basic/BasicRxTxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/basic/BasicRxTxTagLookup.h

        ${CMAKE_CURRENT_LIST_DIR}/src/BasicRxTxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/BasicRxTxTagLookup.cpp
)

add_library(radios-basic-rxtx-settings STATIC ${BASIC_RXTX_FILES})

target_include_directories(radios-basic-rxtx-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(BASIC_RXTX_LIBS
        settings-model-radio-base
        settings-model-radio-basic
        settings-model-meta-radio
)

if (USE_DOTTED_STRING_PATHS)
set(BASIC_RXTX_LIBS
        ${BASIC_RXTX_LIBS}
        settings-model-update-radios-basic-rxtx-lookup
        settings-model-update-util-resolve-one
)
endif()

target_link_libraries(radios-basic-rxtx-settings PUBLIC
        ${BASIC_RXTX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-basic-rxtx-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/BasicRxTxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()