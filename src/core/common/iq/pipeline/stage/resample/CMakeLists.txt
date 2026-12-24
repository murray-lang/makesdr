cmake_minimum_required(VERSION 4.1)

project(core-common-iq-pipeline-stage-resample)

set(RESAMPLE_FILES
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/resample/Decimator.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/resample/Interpolator.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/resample/RateFilter.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/resample/Resampler.h
        ${CMAKE_CURRENT_LIST_DIR}/include/iq/resample/SampleHistory.h
        ${CMAKE_CURRENT_LIST_DIR}/src/Decimator.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/Interpolator.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/RateFilter.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/Resampler.cpp
)

add_library(core-common-iq-pipeline-stage-resample STATIC ${RESAMPLE_FILES})

target_include_directories(core-common-iq-pipeline-stage-resample PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-common-iq-pipeline-stage-resample PUBLIC
        core-common-dsp-constants
        core-common-iq-pipeline-stage-base
)

if(IS_LINUX)
    # For rates that aren't whole multiples (see Resampler.h)
    target_link_libraries(core-common-iq-pipeline-stage-resample PUBLIC core-linux-liquid-dsp)
endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
