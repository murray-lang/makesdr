cmake_minimum_required(VERSION 4.1)

project(radio-clients-base)

set(COMMON_CLIENT_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/radio-clients/RadioClientT.h
)

# Platform-neutral: the platform and settings type come with the transport.
add_library(radio-clients-base INTERFACE ${COMMON_CLIENT_FILES})

target_include_directories(radio-clients-base INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(radio-clients-base INTERFACE
        core-common-transport-client
        settings-model-radio-base
        radios-base
)
