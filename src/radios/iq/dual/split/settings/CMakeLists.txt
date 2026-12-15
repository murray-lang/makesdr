cmake_minimum_required(VERSION 4.1)

project(radios-iq-dual-split-settings)

set(SPLIT_DUAL_IQ_RXTX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SplitBandDualIqRxTxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SplitBandDualIqRxTxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SplitBandDualIqRxTxUpdater.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/SplitBandDualIqRxTxTagLookup.h

        ${CMAKE_CURRENT_LIST_DIR}/src/SplitBandDualIqRxTxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SplitBandDualIqRxTxUpdater.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SplitBandDualIqRxTxTagLookup.cpp
)

add_library(radios-iq-dual-split-settings STATIC ${SPLIT_DUAL_IQ_RXTX_FILES})

target_include_directories(radios-iq-dual-split-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)


set(SPLIT_DUAL_IQ_RXTX_LIBS
        settings-model-radio-base
        settings-model-radio-iq-dual
        settings-model-meta-radio
)

if (USE_DOTTED_STRING_PATHS)
    set(SPLIT_DUAL_IQ_RXTX_LIBS
            ${SPLIT_DUAL_IQ_RXTX_LIBS}
            settings-model-update-util-resolve-one
            settings-model-update-base
    )
endif()
target_link_libraries(radios-iq-dual-split-settings PUBLIC
        ${SPLIT_DUAL_IQ_RXTX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-iq-dual-split-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/SplitBandDualIqRxTxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()