#!/usr/bin/env bash
# Copies the subset of the NXP MCUXpresso SDK that makesdr uses for the
# Teensy 4.1 (i.MX RT1062) into this directory, keeping the SDK's own relative
# paths so a re-import is a straight overwrite.
#
#   ./import.sh /path/to/mcuxsdk
#
# The SDK comes from the MCUXpresso SDK Builder (device MIMXRT1062, GCC). Files
# are copied unmodified. To add a driver, extend FILES below and re-run.
set -euo pipefail

SDK=${1:?usage: $0 /path/to/mcuxsdk}
HERE=$(cd "$(dirname "$0")" && pwd)

[[ -f "$SDK/MCUX_VERSION" ]] || { echo "$SDK doesn't look like an MCUXpresso SDK (no MCUX_VERSION)" >&2; exit 1; }

FILES=(
    # Licence, provenance
    COPYING-BSD-3
    SCR.txt
    MCUX_VERSION

    # CMSIS Core (Cortex-M7)
    arch/arm/CMSIS/Core/Include/cmsis_compiler.h
    arch/arm/CMSIS/Core/Include/cmsis_gcc.h
    arch/arm/CMSIS/Core/Include/cmsis_version.h
    arch/arm/CMSIS/Core/Include/core_cm7.h
    arch/arm/CMSIS/Core/Include/m-profile

    # Device: MIMXRT1062
    devices/RT/RT1060/MIMXRT1062/MIMXRT1062.h
    devices/RT/RT1060/MIMXRT1062/MIMXRT1062_COMMON.h
    devices/RT/RT1060/MIMXRT1062/MIMXRT1062_features.h
    devices/RT/RT1060/MIMXRT1062/fsl_device_registers.h
    devices/RT/RT1060/MIMXRT1062/system_MIMXRT1062.c
    devices/RT/RT1060/MIMXRT1062/system_MIMXRT1062.h
    devices/RT/RT1060/MIMXRT1062/gcc/startup_MIMXRT1062.S
    devices/RT/RT1060/MIMXRT1062/drivers/fsl_clock.c
    devices/RT/RT1060/MIMXRT1062/drivers/fsl_clock.h
    devices/RT/RT1060/MIMXRT1062/drivers/fsl_iomuxc.h
    devices/RT/RT1060/periph
    # IVT + boot data: RT1060 reuses the RT1050 implementation
    devices/RT/RT1050/MIMXRT1052/xip/fsl_flexspi_nor_boot.c
    devices/RT/RT1050/MIMXRT1052/xip/fsl_flexspi_nor_boot.h

    # Drivers
    drivers/common/fsl_common.c
    drivers/common/fsl_common.h
    drivers/common/fsl_common_arm.c
    drivers/common/fsl_common_arm.h
    drivers/igpio/fsl_gpio.c
    drivers/igpio/fsl_gpio.h
    drivers/lpuart/fsl_lpuart.c
    drivers/lpuart/fsl_lpuart.h
    drivers/lpuart/fsl_lpuart_edma.c
    drivers/lpuart/fsl_lpuart_edma.h
    drivers/edma/fsl_edma.c
    drivers/edma/fsl_edma.h
    drivers/dmamux/fsl_dmamux.c
    drivers/dmamux/fsl_dmamux.h
    drivers/sai/fsl_sai.c
    drivers/sai/fsl_sai.h
    drivers/sai/fsl_sai_edma.c
    drivers/sai/fsl_sai_edma.h
    drivers/lpi2c/fsl_lpi2c.c
    drivers/lpi2c/fsl_lpi2c.h
    drivers/lpi2c/fsl_lpi2c_edma.c
    drivers/lpi2c/fsl_lpi2c_edma.h
    drivers/lpspi/fsl_lpspi.c
    drivers/lpspi/fsl_lpspi.h
    drivers/adc_12b1msps_sar/fsl_adc.c
    drivers/adc_12b1msps_sar/fsl_adc.h

    # Debug console (lite) over LPUART
    components/debug_console_lite/fsl_debug_console.c
    components/debug_console_lite/fsl_debug_console.h
    components/uart/fsl_adapter_uart.h
    components/uart/fsl_adapter_lpuart.c
    components/str/fsl_str.c
    components/str/fsl_str.h
    components/assert/fsl_assert.c
    components/assert/fsl_assert.h

    # SGTL5000 codec (Teensy audio shield): codec API -> adapter -> driver -> I2C
    components/codec/fsl_codec_common.c
    components/codec/fsl_codec_common.h
    components/codec/port/fsl_codec_adapter.c
    components/codec/port/fsl_codec_adapter.h
    components/codec/port/sgtl5000/fsl_codec_sgtl_adapter.c
    components/codec/port/sgtl5000/fsl_codec_sgtl_adapter.h
    components/codec/sgtl5000/fsl_sgtl5000.c
    components/codec/sgtl5000/fsl_sgtl5000.h
    components/codec/i2c/fsl_codec_i2c.c
    components/codec/i2c/fsl_codec_i2c.h
    components/i2c/fsl_adapter_i2c.h
    components/i2c/fsl_adapter_lpi2c.c
)

cd "$SDK"
for f in "${FILES[@]}"; do
    [[ -e "$f" ]] || { echo "missing in SDK: $f" >&2; exit 1; }
done
# Wipe previous import (but not this script or our CMakeLists.txt), then copy.
find "$HERE" -mindepth 1 -maxdepth 1 ! -name import.sh ! -name CMakeLists.txt ! -name README.md -exec rm -rf {} +
cp -r --parents "${FILES[@]}" "$HERE/"
find "$HERE" -type d -name doxygen -prune -exec rm -rf {} +

echo "Imported SDK $(tr '\n' ' ' < MCUX_VERSION) into $HERE"
