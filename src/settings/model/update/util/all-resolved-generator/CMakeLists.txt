cmake_minimum_required(VERSION 4.1)

project(settings-model-update-all-resolved-generator)

add_executable(settings-model-update-all-resolved-generator
    main.cpp
)

target_link_libraries(settings-model-update-all-resolved-generator PRIVATE
    settings-model-update-util-resolve-many

    settings-model-update-common
    settings-model-proto
)

target_include_directories(settings-model-update-all-resolved-generator PRIVATE
    ${INCLUDE_DIR}
)

# Pass the source directory to the executable via compile definition
target_compile_definitions(settings-model-update-all-resolved-generator PRIVATE
    SOURCE_PATH="${CMAKE_SOURCE_DIR}/src/settings/model/update"
)

# ---------------------------------------------------------------------------
# Automatic regeneration (native Linux builds only).
#
# The generated *Resolved.h headers are checked in, so cross builds (STM32)
# simply use the committed copies; the generator can't run there anyway.
#
# On native Linux builds the headers are regenerated whenever the generator
# executable is newer than the stamp, i.e. whenever a lookup table (or the
# generator itself, or FieldPath) changes and the generator relinks. The
# generator only rewrites headers whose content changed, so dependants
# rebuild only when a descriptor actually changes.
#
# The headers are deliberately NOT listed as OUTPUT/BYPRODUCTS: they live in
# the source tree, and generated files there can be deleted by "make clean".
# A stamp file in the build tree tracks the run instead.
#
# Only this one custom target owns the command (see the note in
# src/settings/model/proto/CMakeLists.txt about parallel-build races).
# ---------------------------------------------------------------------------
if (NOT CMAKE_CROSSCOMPILING AND CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    set(RESOLVED_STAMP ${CMAKE_CURRENT_BINARY_DIR}/resolved-headers.stamp)

    add_custom_command(
            OUTPUT ${RESOLVED_STAMP}
            COMMAND settings-model-update-all-resolved-generator ${CMAKE_SOURCE_DIR}/src/settings/model/update
            COMMAND ${CMAKE_COMMAND} -E touch ${RESOLVED_STAMP}
            DEPENDS settings-model-update-all-resolved-generator
            COMMENT "Regenerating resolved FieldDescriptor headers"
            VERBATIM
    )
    add_custom_target(settings-model-update-resolved-headers DEPENDS ${RESOLVED_STAMP})



#    # Anything linking a resolved (INTERFACE) library waits for regeneration.
#    # The resolved libraries are defined earlier (update/radio is added before
#    # update/util), so they exist here.
#    foreach (RESOLVED_LIB
#            settings-model-update-radios-basic-rx-resolved
#            settings-model-update-radios-basic-rxtx-resolved
#            settings-model-update-radios-basic-iq-rx-resolved
#            settings-model-update-radios-basic-iq-rxtx-resolved
#            settings-model-update-radios-dual-rx-resolved
#            settings-model-update-radios-dual-iq-rxtx-resolved
#            settings-model-update-radios-dual-split-resolved
#    )
#        add_dependencies(${RESOLVED_LIB} settings-model-update-resolved-headers)
#    endforeach ()

    function(register_resolved_lookup CONSUMER_TARGET LOOKUP_SOURCE INCLUDE_DIR)
        if (TARGET settings-model-update-resolved-headers)
            target_sources(settings-model-update-all-resolved-generator PRIVATE ${LOOKUP_SOURCE})
            target_include_directories(settings-model-update-all-resolved-generator PRIVATE ${INCLUDE_DIR})
            add_dependencies(${CONSUMER_TARGET} settings-model-update-resolved-headers)
        endif ()
    endfunction()
endif ()
