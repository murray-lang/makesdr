cmake_minimum_required(VERSION 4.1)

project(core-common-transport-radio)

set(RADIO_TRANSPORT_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IRadioPublishers.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/radio/IqCapableRadioTransportT.h
)

# IqCapableRadioTransportT is platform-neutral: the platform's recipient and
# dispatch thread are template parameters, so link the platform's transport
# base alongside this.
add_library(core-common-transport-radio INTERFACE ${RADIO_TRANSPORT_FILES})

target_include_directories(core-common-transport-radio INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-common-transport-radio INTERFACE
        core-common-transport-base
        core-common-transport-iq
        core-common-transport-meta
        core-common-transport-metering
        core-common-transport-settings
        core-common-transport-spectrum
        core-common-transport-updates
)

#if(BUILD_TESTING)
#    add_subdirectory(tests)
#endif()
