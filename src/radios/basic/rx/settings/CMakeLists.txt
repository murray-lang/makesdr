cmake_minimum_required(VERSION 4.1)

project(radios-basic-rx-settings)

set(BASIC_RX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/basic/BasicRxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/basic/BasicRxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/basic/BasicRxTagLookup.h

        ${CMAKE_CURRENT_LIST_DIR}/src/BasicRxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/BasicRxTagLookup.cpp
)

add_library(radios-basic-rx-settings STATIC ${BASIC_RX_FILES})

target_include_directories(radios-basic-rx-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(BASIC_RX_LIBS
        settings-model-radio-base
        settings-model-radio-basic
        settings-model-meta-radio
)

if (USE_DOTTED_STRING_PATHS)
    set(BASIC_RX_LIBS
            ${BASIC_RX_LIBS}
            settings-model-update-radios-basic-rx-lookup
            settings-model-update-util-resolve-one
    )
endif()

target_link_libraries(radios-basic-rx-settings PUBLIC
        ${BASIC_RX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-basic-rx-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/BasicRxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()