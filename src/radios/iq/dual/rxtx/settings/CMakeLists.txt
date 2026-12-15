cmake_minimum_required(VERSION 4.1)

project(radios-iq-dual-rxtx-settings)

set(DUAL_IQ_RXTX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxTxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxTxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxTxTagLookup.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxTxUpdater.h

        ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxTxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxTxTagLookup.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxTxUpdater.cpp
)

add_library(radios-iq-dual-rxtx-settings STATIC ${DUAL_IQ_RXTX_FILES})

target_include_directories(radios-iq-dual-rxtx-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(DUAL_IQ_RXTX_LIBS
        settings-model-radio-base
        settings-model-radio-iq-dual
        settings-model-meta-radio
        settings-model-update-radios-dual-iq-rxtx-resolved
)

if (USE_DOTTED_STRING_PATHS)
    set(DUAL_IQ_RXTX_LIBS
            ${DUAL_IQ_RXTX_LIBS}
            settings-model-update-radios-dual-iq-rxtx-lookup
            settings-model-update-util-resolve-one
    )
endif()

target_link_libraries(radios-iq-dual-rxtx-settings PUBLIC
        ${DUAL_IQ_RXTX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-iq-dual-rxtx-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxTxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()
