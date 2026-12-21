cmake_minimum_required(VERSION 4.1)

project(settings-control-usb)

set(USB_CONTROL_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/usb/UsbControlSinkFactoryT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/usb/UsbControlSinksT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/usb/UsbControlSinkTypesT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/usb/FCDHidCmd.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/usb/FunCubeDongleT.h
        ${CMAKE_CURRENT_LIST_DIR}/include/settings/control/usb/SoftRockT.h
)

set(USB_CONTROL_LIBS
        config-struct
        settings-control
        settings-model-radio-base
)

if (FRAMEWORK STREQUAL "linux")
    set(USB_CONTROL_LIBS ${USB_CONTROL_LIBS} core-linux-usb-host)
elseif(CPU_CORE STREQUAL "cm7" OR CPU_CORE STREQUAL "cm4")
    set(USB_CONTROL_LIBS ${USB_CONTROL_LIBS} core-freertos-usb-host)
endif()

add_library(settings-control-usb INTERFACE ${USB_CONTROL_SOURCES})

target_include_directories(settings-control-usb INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(settings-control-usb INTERFACE ${USB_CONTROL_LIBS})
