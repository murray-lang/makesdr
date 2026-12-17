/**
 * @file top_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "top_bar_gen.h"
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

static void top_bar_vfo_frequency_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * top_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "top_bar_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 38);

        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * top_bar = column_create(lv_obj_0, SPACE_SM, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
        lv_obj_set_name(top_bar, "top_bar");
        lv_obj_set_width(top_bar, lv_pct(100));
        lv_obj_set_height(top_bar, LV_SIZE_CONTENT);
        lv_obj_t * row_0 = row_create(top_bar, 0, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * signal_strength = signal_strength_create(row_0);
        lv_obj_set_name(signal_strength, "signal_strength");
        lv_obj_set_flex_grow(signal_strength, 1);

        lv_obj_t * vfo = frequency_display_create(row_0, lv_subject_get_int(subject_frequency), true);
        lv_obj_set_name(vfo, "vfo");
        lv_obj_set_flex_grow(vfo, 1);
        frequency_display_set_size(vfo, FREQUENCY_DISPLAY_SIZE_LARGE);
        lv_subject_add_observer_obj(subject_frequency, top_bar_vfo_frequency_binding_cb, vfo, NULL);
        lv_obj_add_style(vfo, &style_frequency_opaque, 0);

        lv_obj_t * container_0 = container_create(row_0, 8, 0, LV_FLEX_FLOW_COLUMN, 0);
        lv_obj_set_width(container_0, 100);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void top_bar_vfo_frequency_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    frequency_display_set_frequency(obj, lv_subject_get_int(subject_frequency));
}

