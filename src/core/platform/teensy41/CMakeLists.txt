cmake_minimum_required(VERSION 4.1)

# Teensy 4.1: NXP i.MX RT1062 (single Cortex-M7, 600 MHz), 8 MB QSPI flash,
# programmed over USB by PJRC's bootloader chip (no SWD).
project(core-teensy41)

add_subdirectory(NXP)           # vendored MCUXpresso SDK subset (see NXP/import.sh)
add_subdirectory(board)         # boot header, linker script, clocks, pins, MPU, console
add_subdirectory(audio)         # SGTL5000 + SAI/eDMA drivers
add_subdirectory(audio/output)  # AudioOutput for the radio, on those
add_subdirectory(diagnostics)   # crash and hang reports on the console
add_subdirectory(display)       # ILI9341's SPI bus, resistive touch panel
add_subdirectory(dsp)           # FFT
add_subdirectory(gpio)          # digital inputs
add_subdirectory(iq)            # IqSource for the radio: USB audio
add_subdirectory(third-party)
add_subdirectory(time)
add_subdirectory(transport)     # rings between a radio and its client
