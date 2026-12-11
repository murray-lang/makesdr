cmake_minimum_required(VERSION 4.1)

project(core-common-client)

set(COMMON_CLIENT_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/client/RadioClientT.h
)

# Platform-neutral: the platform and settings type come with the transport.
add_library(core-common-client INTERFACE ${COMMON_CLIENT_FILES})

target_include_directories(core-common-client INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-common-client INTERFACE
        core-common-transport-client
        settings-model-radio-base
        radios-base
)
