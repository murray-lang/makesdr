cmake_minimum_required(VERSION 4.1)

project(core-linux-transport-qt)

find_package(Qt6 REQUIRED COMPONENTS Core)

# Qt implementation of the transport: dispatcher/notifier plumbing plus the
# Qt flavours of each ring set and the radio/client side transports.
set(TRANSPORT_QT_HEADERS
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/MessageEvent.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtDispatcher.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtDispatchThread.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtIqCapableRadioTransportT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtIqClientSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtIqMessageRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtIqRadioSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtMetaClientSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtMetaMessageRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtMetaRadioSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtNotifier.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtRecipientT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtRxMeteringClientSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtRxMeteringMessageRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtRxMeteringRadioSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtSettingsClientSideTransportT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtSettingsMessageRingsT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtSettingsRadioSideTransportT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtSpectrumClientSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtSpectrumMessageRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtSpectrumRadioSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtTransportBase.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtUpdateClientSideTransport.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtUpdateMessageRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/qt/QtUpdateRadioSideTransport.h
)

set(TRANSPORT_QT_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/src/QtTransportBase.cpp
)

add_library(core-linux-transport-qt STATIC
        ${TRANSPORT_QT_HEADERS}
        ${TRANSPORT_QT_SOURCES}
)

target_include_directories(core-linux-transport-qt PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-linux-transport-qt PUBLIC
        settings-model-message
        core-common-transport
        Qt6::Core
)

set_target_properties(core-linux-transport-qt PROPERTIES
        AUTOMOC ON
)

add_subdirectory(globals)
