cmake_minimum_required(VERSION 4.1)

project(ui-lvgl)

if(CPU_CORE STREQUAL "cm7")
    add_subdirectory(lvgl_makesdr)
    # Link the LVGL Editor's generated UI library against our LVGL port build.
    # Done here so the generated lvgl/CMakeLists.txt doesn't need editing.
    if(BOARD STREQUAL "teensy41")
        set(LVGL_PORT core-teensy41-lvgl)
    else()
        set(LVGL_PORT core-stm32h745i-lvgl-cm7)
    endif()
    target_link_libraries(lib-ui PUBLIC ${LVGL_PORT})
    if(TARGET lib-ui_user)
        target_link_libraries(lib-ui_user PUBLIC ${LVGL_PORT})
    endif()

    add_subdirectory(RadioDisplay)
endif()
