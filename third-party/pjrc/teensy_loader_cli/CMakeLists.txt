cmake_minimum_required(VERSION 4.1)
project(teensy_loader_cli C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBUSB0 REQUIRED IMPORTED_TARGET libusb)   # libusb-0.1 (libusb-dev)

set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/teensy_loader_cli)
add_executable(teensy_loader_cli ${SRC_DIR}/teensy_loader_cli.c)
target_compile_definitions(teensy_loader_cli PRIVATE USE_LIBUSB)
target_compile_options(teensy_loader_cli PRIVATE -Wall)
target_link_libraries(teensy_loader_cli PRIVATE PkgConfig::LIBUSB0)

install(TARGETS teensy_loader_cli RUNTIME DESTINATION bin)