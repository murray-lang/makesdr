/**
 * @file iq_radio_face_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "iq_radio_face_gen.h"
#include "../../../lvgl_makesdr.h"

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

static void iq_radio_face_centre_frequency_frequency_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * iq_radio_face_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "iq_radio_face_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));

        lv_obj_t * container_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_name(container_1, "container_1");
        static const int32_t container_1_style_grid_column_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(container_1, container_1_style_grid_column_dsc_array_0, 0);
        static const int32_t container_1_style_grid_row_dsc_array_0[] = {32, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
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

        lv_obj_t * spectrum_display = spectrum_display_create(container_1);
        lv_obj_set_name(spectrum_display, "spectrum_display");
        spectrum_display_frequency(spectrum_display, subject_frequency);
        lv_obj_set_style_grid_cell_x_align(spectrum_display, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(spectrum_display, 0, 0);
        lv_obj_set_style_grid_cell_y_align(spectrum_display, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(spectrum_display, 1, 0);

        lv_obj_t * centre_frequency = frequency_display_create(container_1, lv_subject_get_int(subject_centre_frequency), false);
        lv_obj_set_name(centre_frequency, "centre_frequency");
        lv_obj_set_style_grid_cell_column_pos(centre_frequency, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(centre_frequency, 1, 0);
        lv_obj_set_style_grid_cell_x_align(centre_frequency, LV_GRID_ALIGN_CENTER, 0);
        lv_obj_set_style_text_color(centre_frequency, lv_color_hex(0xff8700), 0);
        frequency_display_set_size(centre_frequency, FREQUENCY_DISPLAY_SIZE_SMALL);
        lv_subject_add_observer_obj(subject_centre_frequency, iq_radio_face_centre_frequency_frequency_binding_cb, centre_frequency, NULL);
        lv_obj_add_style(centre_frequency, &style_frequency_transparent, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void iq_radio_face_centre_frequency_frequency_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    frequency_display_set_frequency(obj, lv_subject_get_int(subject_centre_frequency));
}

