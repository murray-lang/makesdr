cmake_minimum_required(VERSION 4.1)


option(BOARD "The box" "")
set_property(CACHE BOARD PROPERTY STRINGS "" "pc" "rpi" "stm32h745i-disco" "teensy41")

option(FRAMEWORK "The software framework. A particular build might involve multiple (e.g. stm32h745i + freertos)" "")
set_property(CACHE FRAMEWORK PROPERTY STRINGS "" "linux" "freertos" "stm32h745i" "teensy41")

option(CPU_CORE "The CPU core to build for" "")
set_property(CACHE CPU_CORE PROPERTY STRINGS "" "cm7" "cm4")

option(EXAMPLE "The name of the example program (the ultimate build target)" "")
set_property(CACHE EXAMPLE PROPERTY STRINGS "" "single-iq-rx" "qt-dual-iq-split-radio")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/modules")

project(makesdr C CXX ASM)

enable_testing()
include(cmake/GoogleTest.cmake)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(MAX_CONTROL_SINKS 4)
set(MAX_CONTROL_SOURCES 4)

# Derive platform family from TARGET_PLATFORM
if(BOARD STREQUAL "stm32h745i-disco")
    set(FRAMEWORK "stm32h745i")

    add_definitions(
            -DIS_STM32
            -DMAX_GPIO=27
            -DGPIO_EVENT_QUEUE_CAPACITY=32
            -DMAX_GPIO_CONTEXT_LENGTH=4
    )
    set(IS_LINUX OFF)
elseif(BOARD STREQUAL "teensy41")
    # NXP i.MX RT1062 via the MCUXpresso SDK (src/core/platform/teensy41)
    set(FRAMEWORK "teensy41")
    add_definitions(
            -DIS_TEENSY41
            -DMAX_GPIO_CONTEXT_LENGTH=4
    )
    # Each takes RAM in the radio whether used or not, and there is hardly any to spare
    set(MAX_CONTROL_SINKS 2)
    set(MAX_CONTROL_SOURCES 1)
    set(IS_LINUX OFF)
elseif(BOARD STREQUAL "rpi")
    set(FRAMEWORK "linux")
    set(IS_LINUX ON)
    add_definitions(-DIS_LINUX)

elseif(BOARD STREQUAL "pc")
    set(FRAMEWORK "linux")
    set(IS_LINUX ON)
    add_definitions(-DIS_LINUX)
endif()

if(FRAMEWORK STREQUAL "linux")
    if(USE_GPIO)
        add_definitions(
            -DMAX_GPIO=27
            -DGPIO_EVENT_QUEUE_CAPACITY=64
            -DMAX_GPIO_CONTEXT_LENGTH=16
        )
    endif()
    set (USE_DOTTED_STRING_PATHS ON)
else()
    set(USE_FREERTOS ON)
    add_definitions(-DUSE_FREERTOS)
#    set (USE_DOTTED_STRING_PATHS OFF)
    set (USE_DOTTED_STRING_PATHS ON)
endif()

if(USE_DOTTED_STRING_PATHS)
    add_definitions(
            -DUSE_DOTTED_STRING_PATHS

    )
endif()

add_definitions(
        # These lengths are one less than the corresponding string sizes in the proto options file ('\0')
        -DMAX_NAME_LENGTH=7
        -DMAX_FIELD_PATH_LENGTH=8
        -DMAX_BAND_LABEL_LENGTH=9
        -DMAX_MODE_LABEL_LENGTH=9
        -DMAX_MODES=10
        -DMAX_ID_LENGTH=16
        -DMAX_DOTTED_STRING_LENGTH=70
        -DMAX_BAND_CATEGORIES=8
        -DMAX_BANDS_PER_CATEGORY=13

        -DMAX_GPIO_LINES_PER_DEVICE=4
        -DMAX_DIGITAL_INPUT_HANDLERS=8
        -DMAX_FIELD_BINDING_SLOTS=8
        -DMAX_FIELD_BINDING_CONTEXTS=2
        -DMAX_DIGITAL_OUTPUT_HANDLERS=4
        -DMAX_USB_CONTROL_SINKS=1

        -DMAX_CONTROL_SINKS=${MAX_CONTROL_SINKS}
        -DMAX_CONTROL_SOURCES=${MAX_CONTROL_SOURCES}
        -DMAX_FREQUENCY_RANGES=2
)

if(USE_ETL)
    add_definitions(-DUSE_ETL)
endif()

# Config structs that a whole config can be a constexpr object of (in flash), instead of
# being filled at runtime (e.g. from JSON). See src/config/struct/.../ConfigBase.h.
if(CONFIG_IS_CONSTEXPR)
    if(NOT USE_ETL)
        message(FATAL_ERROR "CONFIG_IS_CONSTEXPR requires USE_ETL")
    endif()
    add_definitions(-DCONFIG_IS_CONSTEXPR)
endif()

if(USE_GPIO)
    add_definitions(-DUSE_GPIO)
endif()

if(IS_QT)
    add_definitions(-DIS_QT)
endif()

set(THIRD_PARTY_DIR ${CMAKE_SOURCE_DIR}/third-party)
set(NANOPB_DIR ${THIRD_PARTY_DIR}/nanopb)
set(ETL_DIR ${THIRD_PARTY_DIR}/etl)
set(ARDUINO_JSON_DIR ${THIRD_PARTY_DIR}/ArduinoJson)
set(LVGL_DIR ${THIRD_PARTY_DIR}/lvgl)
set(TINYUSB_DIR ${THIRD_PARTY_DIR}/tinyusb_src/src)
set(FREERTOS_DIR ${THIRD_PARTY_DIR}/FreeRTOS-Kernel)
set(WEBSOCKETS_DIR ${THIRD_PARTY_DIR}/libwebsockets)
set(LIQUID_DSP_DIR ${THIRD_PARTY_DIR}/liquid-dsp)
set(TEENSY_LOADER_DIR ${THIRD_PARTY_DIR}/pjrc/teensy_loader_cli)

set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)

# Note: Platform-specific compiler/linker flags are set in the toolchain files
# (arm-none-eabi-toolchain.cmake, linux-toolchain.cmake, etc.)

add_subdirectory(${NANOPB_DIR} nanopb)
add_subdirectory(${ARDUINO_JSON_DIR} arduinoJson)

add_subdirectory(${ETL_DIR} etl)
# ETL_ASSERT is only live when ETL_IS_DEBUG_BUILD is 1, which needs _DEBUG, DEBUG
# or ETL_DEBUG (see etl/platform.h). CMake's Debug config on GCC/Clang defines
# none of them, so without this every etl at() is an unchecked operator[].
target_compile_definitions(etl INTERFACE $<$<CONFIG:Debug>:ETL_DEBUG> ETL_NO_CHECKS)
# The embedded toolchain sets ETL_NO_CHECKS itself (arm-none-eabi-toolchain.cmake),
# which wins over the above and keeps the MCU build exception- and assert-free.


add_subdirectory(src/core)
add_subdirectory(src/settings)
add_subdirectory(src/config)
add_subdirectory(src/radio-clients)
add_subdirectory(src/radios)
add_subdirectory(src/ui)

#include(${CMAKE_SOURCE_DIR}/examples/${BOARD}/${EXAMPLE}/${EXAMPLE}.cmake)
if (CPU_CORE)
    include(${CMAKE_SOURCE_DIR}/examples/${BOARD}/${EXAMPLE}/${CPU_CORE}/${EXAMPLE}.cmake)
else()
    include(${CMAKE_SOURCE_DIR}/examples/${BOARD}/${EXAMPLE}/${EXAMPLE}.cmake)
endif()

