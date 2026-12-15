cmake_minimum_required(VERSION 4.1)

project(radios-iq-single-rxtx-settings)

set(BASIC_IQ_RXTX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxTxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxTxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SingleIqRxTxTagLookup.h

        ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxTxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxTxTagLookup.cpp
)

add_library(radios-iq-single-rxtx-settings STATIC ${BASIC_IQ_RXTX_FILES})

target_include_directories(radios-iq-single-rxtx-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(BASIC_IQ_RXTX_LIBS
        settings-model-radio-base
        settings-model-radio-iq-single
        settings-model-meta-radio
)

if (USE_DOTTED_STRING_PATHS)
    set(BASIC_IQ_RXTX_LIBS
            ${BASIC_IQ_RXTX_LIBS}
            settings-model-update-radios-single-iq-rxtx-lookup
            settings-model-update-util-resolve-one
    )
endif()

target_link_libraries(radios-iq-single-rxtx-settings PUBLIC
        ${BASIC_IQ_RXTX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-iq-single-rxtx-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/SingleIqRxTxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()