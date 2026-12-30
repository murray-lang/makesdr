cmake_minimum_required(VERSION 4.1)

project(core-freertos-transport)

set(FREERTOS_TRANSPORT_BASE_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/SemaphoreNotifier.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/FieldUpdateQueue.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/TaskDispatcher.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/TaskDispatchThread.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/TaskMessageRings.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/TaskNotifier.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/TaskNotify.h
        ${CMAKE_CURRENT_LIST_DIR}/include/transport/freertos/TaskRecipientT.h
)

add_library(core-freertos-transport INTERFACE ${FREERTOS_TRANSPORT_BASE_FILES})

target_include_directories(core-freertos-transport INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-freertos-transport INTERFACE
        core-common-transport
        core-freertos-thread
)
