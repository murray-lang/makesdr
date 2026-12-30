cmake_minimum_required(VERSION 4.1)

project(radios-iq-base)

add_library(radios-iq-base INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/include/radios/iq/IqRxBaseT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/radios/iq/IqRxTxBaseT.h
)

target_include_directories(radios-iq-base INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)
target_link_libraries(radios-iq-base INTERFACE
        core-common-iq-base
        core-common-iq-pipeline-stage-correction
        settings-control
        settings-model-radio-base
        settings-model-radio-iq-common
)