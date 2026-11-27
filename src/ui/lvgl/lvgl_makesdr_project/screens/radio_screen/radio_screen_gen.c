/**
 * @file radio_screen_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "radio_screen_gen.h"
#include "../../lvgl_makesdr_project.h"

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

    #if LVGL_MAKESDR_PROJECT_CHECK_COMPILE_TARGET(LVGL_MAKESDR_PROJECT_TARGET_ALL)
    if (lvgl_makesdr_project_check_target(LVGL_MAKESDR_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "radio_screen_#");
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);

        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * container_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(container_1, "container_1");
        static const int32_t container_1_style_grid_column_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(container_1, container_1_style_grid_column_dsc_array_0, 0);
        static const int32_t container_1_style_grid_row_dsc_array_0[] = {32, LV_GRID_FR(1), LV_GRID_FR(1), 38, LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_row_dsc_array(container_1, container_1_style_grid_row_dsc_array_0, 0);
        lv_obj_set_style_pad_column(container_1, 4, 0);
        lv_obj_set_style_pad_row(container_1, 1, 0);
        lv_obj_set_style_layout(container_1, LV_LAYOUT_GRID, 0);
        lv_obj_set_width(container_1, lv_pct(100));
        lv_obj_set_height(container_1, lv_pct(100));
        lv_obj_add_style(container_1, &style_screen_dark, 0);
        lv_obj_set_style_enabled(container_1, &style_screen_dark, 0, true);
        lv_obj_t * top_bar_0 = top_bar_create(container_1);
        lv_obj_set_style_grid_cell_x_align(top_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(top_bar_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(top_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(top_bar_0, 0, 0);

        lv_obj_t * panadapter = panadapter_create(container_1);
        lv_obj_set_name(panadapter, "panadapter");
        lv_obj_set_style_grid_cell_x_align(panadapter, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(panadapter, 0, 0);
        lv_obj_set_style_grid_cell_y_align(panadapter, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(panadapter, 1, 0);
        lv_obj_set_style_bg_color(panadapter, lv_color_hex(0x0e2c4b), 0);
        lv_obj_set_style_bg_opa(panadapter, (255 * 100 / 100), 0);

        lv_obj_t * waterfall = lv_obj_create(container_1);
        lv_obj_set_name(waterfall, "waterfall");
        lv_obj_set_style_grid_cell_x_align(waterfall, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(waterfall, 0, 0);
        lv_obj_set_style_grid_cell_y_align(waterfall, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(waterfall, 2, 0);
        lv_obj_set_style_bg_color(waterfall, lv_color_hex(0x0e2c4b), 0);
        lv_obj_set_style_bg_opa(waterfall, (255 * 100 / 100), 0);
        lv_obj_t * waterfall_label = lv_label_create(waterfall);
        lv_obj_set_name(waterfall_label, "waterfall_label");
        lv_label_set_text(waterfall_label, "Waterfall");
        lv_obj_set_align(waterfall_label, LV_ALIGN_CENTER);

        lv_obj_t * bottom_bar_0 = bottom_bar_create(container_1);
        lv_obj_set_style_grid_cell_x_align(bottom_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(bottom_bar_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(bottom_bar_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(bottom_bar_0, 3, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

