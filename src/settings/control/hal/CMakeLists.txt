cmake_minimum_required(VERSION 4.1)

project(settings-control-hal)

#if (USE_GPIO)
    add_subdirectory(digital)
#endif()

add_subdirectory(usb)

if (FRAMEWORK STREQUAL "linux") # Deal with other platforms properly as they are implemented
#    add_subdirectory(usb)
#    add_subdirectory(FunCubeDongle)
endif()