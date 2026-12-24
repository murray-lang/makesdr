cmake_minimum_required(VERSION 4.1)

project(core-teensy41-dsp)

# Fft.h on ARM's CMSIS-DSP. The STM32H745's copy serves unchanged: the header and
# library depend only on the core, and the RT1062 is a Cortex-M7 too. (This one is
# the double-precision FPU build, which the RT1062 has.)
# TODO: move both somewhere board-neutral.
set(CMSIS_DSP_DIR ${CMAKE_SOURCE_DIR}/src/core/platform/stm32h745i/ST/math)
set(CMSIS_FFT_DIR ${CMAKE_SOURCE_DIR}/src/core/platform/stm32h745i/dsp/transforms/fft)

add_library(core-teensy41-dsp-transforms-fft INTERFACE)
target_include_directories(core-teensy41-dsp-transforms-fft INTERFACE
        ${INCLUDE_DIR}
        ${CMSIS_FFT_DIR}/include
)
target_include_directories(core-teensy41-dsp-transforms-fft SYSTEM INTERFACE
        ${CMSIS_DSP_DIR}/include
)
target_link_libraries(core-teensy41-dsp-transforms-fft INTERFACE
        core-common-samples
        core-common-dsp-window
        core-teensy41-nxp          # CMSIS Core headers
        ${CMSIS_DSP_DIR}/lib/libarm_cortexM7lfdp_math.a
)
