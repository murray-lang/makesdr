cmake_minimum_required(VERSION 4.1)

project(radios-iq-single-rx-settings)

set(BASIC_IQ_RX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxTagLookup.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxUpdater.h

        ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxTagLookup.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxUpdater.cpp
)

add_library(radios-iq-single-rx-settings STATIC ${BASIC_IQ_RX_FILES})

target_include_directories(radios-iq-single-rx-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(BASIC_IQ_RX_LIBS
        settings-model-radio-base
        settings-model-radio-iq-single
        settings-model-meta-radio
)

if (USE_DOTTED_STRING_PATHS)
    set(BASIC_IQ_RX_LIBS
            ${BASIC_IQ_RX_LIBS}
            settings-model-update-util-resolve-one
    )
endif()

target_link_libraries(radios-iq-single-rx-settings PUBLIC
        ${BASIC_IQ_RX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-iq-single-rx-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()