cmake_minimum_required(VERSION 4.1)

project(core-common-dsp-transforms-power-spectrum)

set(POWER_SPECTRUM_SOURCES
        ${CMAKE_CURRENT_LIST_DIR}/include/dsp/transforms/power-spectrum/PowerSpectrumT.h
)

add_library(core-common-dsp-transforms-power-spectrum INTERFACE ${POWER_SPECTRUM_SOURCES})

target_include_directories(core-common-dsp-transforms-power-spectrum INTERFACE
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

if (FRAMEWORK STREQUAL "teensy41")
    target_link_libraries(core-common-dsp-transforms-power-spectrum INTERFACE
            core-teensy41-dsp-transforms-fft
    )
elseif (CPU_CORE STREQUAL "cm4")
    target_link_libraries(core-common-dsp-transforms-power-spectrum INTERFACE
            core-stm32h745i-cm4-dsp-transforms-fft
    )
elseif(CPU_CORE STREQUAL "cm7")
    target_link_libraries(core-common-dsp-transforms-power-spectrum INTERFACE
            core-stm32h745i-cm7-dsp-transforms-fft
    )
else()
    target_link_libraries(core-common-dsp-transforms-power-spectrum INTERFACE
            core-common-dsp-transforms-fft-pocket
    )
endif()

target_link_libraries(core-common-dsp-transforms-power-spectrum INTERFACE
        core-common-dsp-constants
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
