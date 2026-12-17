# Flash targets for embedded examples.
#
#   makesdr_add_flash_target(<target>
#       OPENOCD_CONFIG <config>              OpenOCD -f argument: a path, or a
#                                            script name, e.g. board/xyz.cfg
#       [CUBEPROGRAMMER_ARGS <arg>...])      extra STM32_Programmer_CLI options
#
# Adds FLASH_<target>, which builds <target> and programs it onto the board,
# so flashing works the same from any editor or the command line, e.g.
#   cmake --build --preset CM7-single-iq-rx-debug-flash
#
# FLASH_TOOL picks the programmer:
#   openocd         (default) free, in the dev container image. Only erases the
#                   sectors it writes, so flashing one core leaves the other.
#   cubeprogrammer  ST's STM32_Programmer_CLI (not redistributable, so host
#                   only). Must be on PATH or set STM32_PROGRAMMER_CLI.
include_guard(GLOBAL)

set(FLASH_TOOL "openocd" CACHE STRING "Programmer used by FLASH_<target> targets: openocd or cubeprogrammer")
set_property(CACHE FLASH_TOOL PROPERTY STRINGS openocd cubeprogrammer)

function(makesdr_add_flash_target target)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "OPENOCD_CONFIG" "CUBEPROGRAMMER_ARGS")
    if(arg_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "makesdr_add_flash_target: unknown arguments ${arg_UNPARSED_ARGUMENTS}")
    endif()

    set(elf "$<TARGET_FILE:${target}>")

    if(FLASH_TOOL STREQUAL "openocd")
        if(NOT arg_OPENOCD_CONFIG)
            message(FATAL_ERROR "makesdr_add_flash_target(${target}): OPENOCD_CONFIG is required")
        endif()
        find_program(OPENOCD_EXECUTABLE openocd)
        set(tool "${OPENOCD_EXECUTABLE}")
        set(command "${OPENOCD_EXECUTABLE}" -f "${arg_OPENOCD_CONFIG}"
                    -c "program ${elf} verify reset exit")
    elseif(FLASH_TOOL STREQUAL "cubeprogrammer")
        find_program(STM32_PROGRAMMER_CLI STM32_Programmer_CLI)
        set(tool "${STM32_PROGRAMMER_CLI}")
        set(command "${STM32_PROGRAMMER_CLI}" --connect port=SWD ${arg_CUBEPROGRAMMER_ARGS}
                    --write "${elf}" --verify --start)
    else()
        message(FATAL_ERROR "FLASH_TOOL must be openocd or cubeprogrammer, not '${FLASH_TOOL}'")
    endif()

    # A missing programmer shouldn't stop configuring (CI never flashes), only
    # the flash target itself.
    if(NOT tool)
        set(command "${CMAKE_COMMAND}" -E echo "FLASH_${target}: ${FLASH_TOOL} not found (FLASH_TOOL=${FLASH_TOOL})"
            COMMAND "${CMAKE_COMMAND}" -E false)
    endif()

    add_custom_target(FLASH_${target}
        COMMAND ${command}
        DEPENDS ${target}
        USES_TERMINAL
        VERBATIM
    )
endfunction()

# Teensy flash target.
#
#   makesdr_add_teensy_flash_target(<target> MCU <mcu>)   e.g. MCU TEENSY41
#
# Adds FLASH_<target>, which builds <target>, converts it to Intel hex and
# programs it with PJRC's teensy_loader_cli (built from third-party/pjrc for
# the host; needs libusb-dev and PJRC's udev rules). Press the Teensy's button
# when prompted: firmware without PJRC's USB stack can't be rebooted into the
# bootloader remotely. The loader gives up after 60 s instead of waiting forever.
function(makesdr_add_teensy_flash_target target)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "MCU" "")
    if(arg_UNPARSED_ARGUMENTS OR NOT arg_MCU)
        message(FATAL_ERROR "usage: makesdr_add_teensy_flash_target(<target> MCU <mcu>)")
    endif()

    set(hex "$<TARGET_FILE_DIR:${target}>/${target}.hex")
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex "$<TARGET_FILE:${target}>" "${hex}"
        VERBATIM
    )

    if(NOT TARGET teensy_loader_host)
        include(ExternalProject)
        # Built with the host compiler: no CMAKE_TOOLCHAIN_FILE is passed on.
        ExternalProject_Add(teensy_loader_host
            SOURCE_DIR   ${TEENSY_LOADER_DIR}
            BINARY_DIR   ${CMAKE_BINARY_DIR}/host/teensy_loader_cli
            CMAKE_ARGS   -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=${CMAKE_BINARY_DIR}/host
            EXCLUDE_FROM_ALL TRUE
        )
    endif()

    add_custom_target(FLASH_${target}
        COMMAND timeout --foreground 60
                ${CMAKE_BINARY_DIR}/host/bin/teensy_loader_cli --mcu=${arg_MCU} -w -v "${hex}"
        DEPENDS ${target} teensy_loader_host
        USES_TERMINAL
        VERBATIM
    )
endfunction()
