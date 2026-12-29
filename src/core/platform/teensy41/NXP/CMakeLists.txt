cmake_minimum_required(VERSION 4.1)

# NXP MCUXpresso SDK subset for the i.MX RT1062, built with plain CMake rather
# than NXP's west/Kconfig system. Files under this directory are copied
# unmodified by import.sh; this CMakeLists.txt is ours.
project(core-teensy41-nxp)

set(NXP_DIR ${CMAKE_CURRENT_LIST_DIR})
set(NXP_DEVICE_DIR ${NXP_DIR}/devices/RT/RT1060/MIMXRT1062)

# Startup (vector table) and the IVT/boot data must reach the final link as
# object files: nothing references them by symbol, so a static library would
# let the linker silently drop them, leaving an image the boot ROM won't run.
set(TEENSY41_STARTUP_FILE ${NXP_DEVICE_DIR}/gcc/startup_MIMXRT1062.S)
set_source_files_properties(${TEENSY41_STARTUP_FILE} PROPERTIES
        COMPILE_OPTIONS "-D__STARTUP_CLEAR_BSS;-D__STARTUP_INITIALIZE_NONCACHEDATA")
add_library(core-teensy41-nxp-boot OBJECT
        ${TEENSY41_STARTUP_FILE}
        ${NXP_DIR}/devices/RT/RT1050/MIMXRT1052/xip/fsl_flexspi_nor_boot.c   # shared by RT1060
)
# fsl_flexspi_nor_boot.h needs BOARD_FLASH_SIZE (from board.h).
target_link_libraries(core-teensy41-nxp-boot PRIVATE core-teensy41-board-headers)

add_library(core-teensy41-nxp STATIC
        ${NXP_DEVICE_DIR}/system_MIMXRT1062.c
        ${NXP_DEVICE_DIR}/drivers/fsl_clock.c
        ${NXP_DIR}/drivers/common/fsl_common.c
        ${NXP_DIR}/drivers/common/fsl_common_arm.c
        ${NXP_DIR}/drivers/igpio/fsl_gpio.c
        ${NXP_DIR}/drivers/lpuart/fsl_lpuart.c
        ${NXP_DIR}/components/debug_console_lite/fsl_debug_console.c
        ${NXP_DIR}/components/uart/fsl_adapter_lpuart.c
        ${NXP_DIR}/components/str/fsl_str.c
        ${NXP_DIR}/components/assert/fsl_assert.c
        # Audio: SAI + eDMA, SGTL5000 over LPI2C
        ${NXP_DIR}/drivers/sai/fsl_sai.c
        ${NXP_DIR}/drivers/edma/fsl_edma.c          # also defines the DMAn_DMAm IRQ handlers
        ${NXP_DIR}/drivers/dmamux/fsl_dmamux.c
        ${NXP_DIR}/drivers/lpi2c/fsl_lpi2c.c
        ${NXP_DIR}/components/i2c/fsl_adapter_lpi2c.c
        ${NXP_DIR}/components/codec/i2c/fsl_codec_i2c.c
        ${NXP_DIR}/components/codec/sgtl5000/fsl_sgtl5000.c   # register access + defines only
        # Display: SPI, and the ADC for its resistive touch panel
        ${NXP_DIR}/drivers/lpspi/fsl_lpspi.c
        ${NXP_DIR}/drivers/adc_12b1msps_sar/fsl_adc.c
)

target_include_directories(core-teensy41-nxp SYSTEM PUBLIC
        ${NXP_DIR}/arch/arm/CMSIS/Core/Include
        ${NXP_DEVICE_DIR}
        ${NXP_DEVICE_DIR}/drivers
        ${NXP_DIR}/devices/RT/RT1060/periph
        ${NXP_DIR}/devices/RT/RT1050/MIMXRT1052/xip
        ${NXP_DIR}/drivers/common
        ${NXP_DIR}/drivers/igpio
        ${NXP_DIR}/drivers/lpuart
        ${NXP_DIR}/components/debug_console_lite
        ${NXP_DIR}/components/uart
        ${NXP_DIR}/components/str
        ${NXP_DIR}/components/assert
        ${NXP_DIR}/drivers/sai
        ${NXP_DIR}/drivers/edma
        ${NXP_DIR}/drivers/dmamux
        ${NXP_DIR}/drivers/lpi2c
        ${NXP_DIR}/drivers/lpspi
        ${NXP_DIR}/drivers/adc_12b1msps_sar
        ${NXP_DIR}/components/i2c
        ${NXP_DIR}/components/codec/i2c
        ${NXP_DIR}/components/codec/sgtl5000
)

target_compile_definitions(core-teensy41-nxp PUBLIC
        CPU_MIMXRT1062DVJ6A             # Teensy 4.1's part
        XIP_EXTERNAL_FLASH=1            # running from QSPI: clock init leaves FlexSPI alone
        XIP_BOOT_HEADER_ENABLE=1        # emit IVT + boot data
        MCUXPRESSO_SDK
        SDK_DEBUGCONSOLE=1              # PRINTF -> SDK debug console (not newlib printf)
        # Give up on a stuck I2C bus (or missing codec) after tens of ms: by default
        # LPI2C waits for ever.
        I2C_RETRY_TIMES=1000000U
        PRINTF_FLOAT_ENABLE=0
        PRINTF_ADVANCED_ENABLE=1        # SDK PRINTF: length modifiers (%lu), width/padding
)

# The SDK's own sources aren't ours to fix; keep their warnings out of our logs.
target_compile_options(core-teensy41-nxp PRIVATE -w)
target_compile_options(core-teensy41-nxp-boot PRIVATE -w)
target_link_libraries(core-teensy41-nxp-boot PRIVATE core-teensy41-nxp)
