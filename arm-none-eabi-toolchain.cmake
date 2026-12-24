cmake_minimum_required(VERSION 3.15)

set(CMAKE_SYSTEM_NAME Generic-ELF)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)

if(NOT ARM_TOOLCHAIN_DIR AND DEFINED ENV{ARM_TOOLCHAIN_DIR})
    set(ARM_TOOLCHAIN_DIR "$ENV{ARM_TOOLCHAIN_DIR}")
endif()

# CMake re-reads this file inside try_compile projects; forward the variable
# so a -D value isn't lost there.
if(NOT "ARM_TOOLCHAIN_DIR" IN_LIST CMAKE_TRY_COMPILE_PLATFORM_VARIABLES)
    list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES ARM_TOOLCHAIN_DIR)
endif()

if(ARM_TOOLCHAIN_DIR)
    if(NOT EXISTS "${ARM_TOOLCHAIN_DIR}/bin/arm-none-eabi-gcc")
        message(FATAL_ERROR
                "ARM_TOOLCHAIN_DIR='${ARM_TOOLCHAIN_DIR}' does not contain bin/arm-none-eabi-gcc")
    endif()
    set(TOOL_PREFIX "${ARM_TOOLCHAIN_DIR}/bin/arm-none-eabi-")
else()
    set(TOOL_PREFIX "arm-none-eabi-")
endif()
set(CMAKE_C_COMPILER ${TOOL_PREFIX}gcc)
set(CMAKE_CXX_COMPILER ${TOOL_PREFIX}g++)
set(CMAKE_ASM_COMPILER ${TOOL_PREFIX}gcc)
set(CMAKE_OBJCOPY ${TOOL_PREFIX}objcopy)
set(CMAKE_SIZE ${TOOL_PREFIX}size)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Common ARM embedded compiler flags
add_compile_options(
    -fno-exceptions
    -ffunction-sections
    -fdata-sections
    -Wall
    -fstack-usage
#    -fcyclomatic-complexity # An ST-only flag. Not supported by official Arm GCC
    -static
    # No -MMD/-MP here: CMake adds -MD itself, and -MMD would override it and
    # drop -isystem headers (e.g. ETL) from dependency tracking.
)

# C++ specific flags
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>)

# Common ARM embedded linker flags
add_link_options(
    -Wl,--gc-sections
#    --specs=nosys.specs
    --specs=nano.specs
    -Wl,--start-group -lc -lm -Wl,--end-group
)

# ASM flags
set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} -x assembler-with-cpp -MMD -MP")

# Build type specific flags
set(CMAKE_C_FLAGS_DEBUG "-g3 -O0 -g")
set(CMAKE_CXX_FLAGS_DEBUG "-g3 -O0 -g")
if (BOARD STREQUAL "teensy41")
    # Unoptimised, the code that runs from the ITCM doesn't fit in it
    set(CMAKE_C_FLAGS_DEBUG "-g3 -Og -g")
    set(CMAKE_CXX_FLAGS_DEBUG "-g3 -Og -g")
endif()
#set(CMAKE_C_FLAGS_RELEASE "-Os -flto")
#set(CMAKE_CXX_FLAGS_RELEASE "-Os  -flto")
set(CMAKE_C_FLAGS_RELEASE "-Os")
set(CMAKE_CXX_FLAGS_RELEASE "-Os")

# ETL configuration for embedded targets
add_compile_definitions(
    ETL_TARGET_DEVICE_GENERIC=1
    ETL_NO_CHECKS=1
    # Tell ETL to not use STL (it will use its own implementations or compiler intrinsics)
    # This doesn't prevent our code from using std::complex, std::vector, etc.
    ETL_NO_STL=1
    # Use the compiler's std::initializer_list rather than ETL's own definition.
    # (ETL_NO_INITIALIZER_LIST would instead remove initializer_list constructors
    # from all ETL containers, breaking brace-initialisation of etl::vector etc.)
    ETL_FORCE_STD_INITIALIZER_LIST=1
)

add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-fpermissive>)

# CPU-specific flags (set by TARGET_PLATFORM in main CMakeLists.txt)
if(CPU_CORE STREQUAL "cm7")
    add_compile_options(-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
    add_link_options(-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
    set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard")
    set(CMAKE_SYSTEM_PROCESSOR cortex-m7)
elseif(CPU_CORE STREQUAL "cm4")
    add_compile_options(-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
    add_link_options(-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
    set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard")
    set(CMAKE_SYSTEM_PROCESSOR cortex-m4)
endif()
