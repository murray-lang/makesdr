cmake_minimum_required(VERSION 4.1)

project(radios-iq-dual-rx-settings) # radios-iq-dual-rx-settings

set(DUAL_IQ_RX_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxResolved.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxSettings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxTagLookup.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/model/radio/iq/DualIqRxUpdater.h
        ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxSettings.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxUpdater.cpp
)

add_library(radios-iq-dual-rx-settings STATIC ${DUAL_IQ_RX_FILES})

target_include_directories(radios-iq-dual-rx-settings PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

set(DUAL_IQ_RX_LIBS
        settings-model-radio-base
        settings-model-radio-iq-dual
        settings-model-meta-radio
        settings-model-update-radios-dual-rx-resolved
)

if (USE_DOTTED_STRING_PATHS)
    set(DUAL_IQ_RX_LIBS
            ${DUAL_IQ_RX_LIBS}
            settings-model-update-radios-dual-iq-rx-lookup
            settings-model-update-util-resolve-one
    )
endif()

target_link_libraries(radios-iq-dual-rx-settings PUBLIC
        ${DUAL_IQ_RX_LIBS}
)

if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    register_resolved_lookup(radios-iq-dual-rx-settings
            ${CMAKE_CURRENT_LIST_DIR}/src/DualIqRxTagLookup.cpp
            ${CMAKE_CURRENT_LIST_DIR}/include)
endif()