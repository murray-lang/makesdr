/**
 * @file radio_screen_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "radio_screen_gen.h"
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * radio_screen_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "radio_screen_#");

        lv_obj_t * screen_container = lv_obj_create(lv_obj_0);
        lv_obj_set_name(screen_container, "screen_container");
        lv_obj_set_style_layout(screen_container, LV_LAYOUT_GRID, 0);
        static const int32_t screen_container_style_grid_column_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(screen_container, screen_container_style_grid_column_dsc_array_0, 0);
        static const int32_t screen_container_style_grid_row_dsc_array_0[] = {LV_GRID_FR(1), 38, LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_row_dsc_array(screen_container, screen_container_style_grid_row_dsc_array_0, 0);
        lv_obj_set_style_pad_all(screen_container, 0, 0);
        lv_obj_set_style_pad_column(screen_container, 4, 0);
        lv_obj_set_style_pad_row(screen_container, 1, 0);
        lv_obj_set_width(screen_container, lv_pct(100));
        lv_obj_set_height(screen_container, lv_pct(100));
        lv_obj_add_style(screen_container, &style_screen_dark, 0);
        lv_obj_set_style_enabled(screen_container, &style_screen_dark, 0, true);
        lv_obj_t * iq_radio_face_0 = iq_radio_face_create(screen_container);
        lv_obj_set_width(iq_radio_face_0, lv_pct(100));
        lv_obj_set_style_grid_cell_x_align(iq_radio_face_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(iq_radio_face_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(iq_radio_face_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(iq_radio_face_0, 0, 0);

        lv_obj_t * radio_menus_0 = radio_menus_create(screen_container);
        lv_obj_set_style_grid_cell_x_align(radio_menus_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(radio_menus_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(radio_menus_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(radio_menus_0, 0, 0);

        lv_obj_t * bottom_bar_0 = bottom_bar_create(screen_container);
        lv_obj_set_style_grid_cell_x_align(bottom_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(bottom_bar_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(bottom_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(bottom_bar_0, 1, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

