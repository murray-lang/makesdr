cmake_minimum_required(VERSION 4.1)

project(core-common-transport)

# Platform-independent message transport: rings, publishers and the
# radio/client side transport templates. Header-only, so splitting it into
# finer libraries buys nothing; only what a consumer instantiates is compiled.
set(COMMON_TRANSPORT_FILES
        # Base message rings
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IDispatchThreadHost.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IMessagePublisherT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IMessageRingConsumer.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IMessageSubscriberT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MessageRingBufferT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MessageRingSinkT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MessageRingSourceT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MessageRingT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/PayloadTypeBits.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/RecipientSideT.h

        # IQ
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IqClientSideRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IqMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IqPublisher.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IqRadioSideRingsT.h

        # Meta
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MetaClientSideRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MetaMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/MetaRadioSideRingsT.h

        # Metering
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/RxMeteringClientSideRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/RxMeteringMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/RxMeteringPublisher.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/RxMeteringRadioSideRingsT.h

        # Settings
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SettingsClientSideRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SettingsMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SettingsRadioSideRingsT.h

        # Spectrum
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SpectrumClientSideRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SpectrumMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SpectrumPublisher.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SpectrumRadioSideRingsT.h

        # Updates
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/UpdateClientSideRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/UpdateMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/UpdateRadioSideRingsT.h

        # Radio and client side aggregates
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/IRadioPublishers.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/radio/IqCapableRadioTransportT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/client/IqCapableClientTransportT.h
)

add_library(core-common-transport INTERFACE ${COMMON_TRANSPORT_FILES})

target_include_directories(core-common-transport INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-common-transport INTERFACE
        settings-model-message
        settings-model-update-base
        settings-model-radio-base
        settings-model-radio-iq-common
        settings-model-radio-iq-single
        settings-model-meta-mode
        settings-model-meta-band
        etl::etl
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
