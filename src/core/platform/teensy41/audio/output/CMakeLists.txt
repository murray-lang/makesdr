cmake_minimum_required(VERSION 4.1)

# The radio's audio output (AudioOutputBase) on the Teensy's audio drivers.
project(core-teensy41-audio-output)

add_library(core-teensy41-audio-output STATIC
        ${CMAKE_CURRENT_LIST_DIR}/include/audio/AudioOutputFactory.h
        ${CMAKE_CURRENT_LIST_DIR}/include/audio/AudioOutputVariant.h
        ${CMAKE_CURRENT_LIST_DIR}/include/audio/SaiAudioOutput.h
        ${CMAKE_CURRENT_LIST_DIR}/src/AudioOutputFactory.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/SaiAudioOutput.cpp
)

target_include_directories(core-teensy41-audio-output PUBLIC
        ${INCLUDE_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(core-teensy41-audio-output PUBLIC
        config-struct
        core-common-audio-base
        core-common-iq-pipeline-stage-resample
        core-common-samples
        core-teensy41-audio
        settings-model-radio-base
        etl::etl
)
