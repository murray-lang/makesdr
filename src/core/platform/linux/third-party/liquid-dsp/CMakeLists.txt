cmake_minimum_required(VERSION 4.1)

project(core-linux-liquid-dsp)

set(BUILD_EXAMPLES OFF)
set(BUILD_AUTOTESTS OFF)
set(BUILD_BENCHMARKS OFF)
set(BUILD_SHARED_LIBS OFF)
set(BUILD_STATIC_LIBS ON)
set(FIND_FFTW OFF)
set(ENABLE_LOGGING OFF)

# Not our code, so its compiler warnings are only noise here. Restored afterwards: for liquid only.
get_directory_property(OPTIONS_BEFORE_LIQUID COMPILE_OPTIONS)
add_compile_options(-w)
add_subdirectory(${LIQUID_DSP_DIR} ${CMAKE_BINARY_DIR}/liquid-dsp-linux)
set_directory_properties(PROPERTIES COMPILE_OPTIONS "${OPTIONS_BEFORE_LIQUID}")

add_library(core-linux-liquid-dsp STATIC src/dummy.c)

target_include_directories(core-linux-liquid-dsp PUBLIC
        ${LIQUID_DSP_DIR}/include
        ${CMAKE_BINARY_DIR}/liquid-dsp-linux
)

target_link_libraries(core-linux-liquid-dsp PUBLIC liquid-static)
