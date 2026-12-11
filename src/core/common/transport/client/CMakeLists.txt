cmake_minimum_required(VERSION 4.1)

project(core-common-transport-client)

set(COMMON_TRANSPORT_CLIENT_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/client/IqCapableClientTransportT.h
)

# Platform-neutral: the platform's recipient and dispatcher are template
# parameters, so link the platform's transport base alongside this.
add_library(core-common-transport-client INTERFACE ${COMMON_TRANSPORT_CLIENT_FILES})

target_include_directories(core-common-transport-client INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-common-transport-client INTERFACE
        core-common-transport-base
        core-common-transport-meta
        core-common-transport-metering
        core-common-transport-settings
        core-common-transport-spectrum
        core-common-transport-updates
)
