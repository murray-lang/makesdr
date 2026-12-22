cmake_minimum_required(VERSION 4.1)

project(settings-persist)

# Header-only: SettingsPersisterT is a template on the radio's settings type and
# the platform's FileStore.
add_library(settings-persist INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/persist/SettingsObserverT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/persist/SettingsPersisterT.h
)
target_include_directories(settings-persist INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)

set(SETTINGS_PERSIST_LIBS
        core-common-storage-base
        core-common-storage-record
        core-common-thread
        core-common-time
        settings-model-message
        settings-model-update-base
)

if(IS_LINUX)
    list(APPEND SETTINGS_PERSIST_LIBS core-linux-thread core-linux-time)
elseif(FRAMEWORK STREQUAL "stm32h745i")
    list(APPEND SETTINGS_PERSIST_LIBS core-freertos-thread core-stm32h745i-time-${CPU_CORE})
else()
    list(APPEND SETTINGS_PERSIST_LIBS core-freertos-thread)
endif()

target_link_libraries(settings-persist INTERFACE ${SETTINGS_PERSIST_LIBS})
