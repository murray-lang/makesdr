/**
 * @file levels_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "levels_gen.h"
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

static void levels_mute_button_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void levels_set_subject_cb(lv_event_t * e);
static void levels_unmute_button_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void levels_set_subject_cb_2(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * levels_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "levels_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);

        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * panel_0 = panel_create(lv_obj_0, SPACE_MD, SPACE_SM, LV_FLEX_FLOW_COLUMN, 0);
        lv_obj_set_width(panel_0, lv_pct(100));
        lv_obj_add_style(panel_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(panel_0, &style_screen_dark, 0, true);
        lv_obj_t * row_0 = row_create(panel_0, 0, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_style_pad_left(row_0, SPACE_LG, 0);
        lv_obj_t * slider_0 = slider_create(row_0, subject_volume, 0, 100, COLOR_ACCENT);
        lv_obj_set_flex_grow(slider_0, 1);
        lv_obj_set_height(slider_0, LV_SIZE_CONTENT);
        lv_obj_t * lv_label_0 = lv_label_create(slider_0);
        lv_label_set_text(lv_label_0, "Volume");
        lv_obj_set_style_pad_left(lv_label_0, 10, 0);

        lv_obj_t * lv_label_1 = lv_label_create(slider_0);
        lv_label_bind_text(lv_label_1, subject_volume, "%d%%");
        lv_obj_set_style_align(lv_label_1, LV_ALIGN_CENTER, 0);

        lv_obj_t * mute_button = button_create(row_0, "", icon_volume_off, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(mute_button, "mute_button");
        lv_subject_add_observer_obj(subject_volume_mute, levels_mute_button_hidden_binding_cb, mute_button, NULL);
        lv_obj_add_event_cb(mute_button, levels_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * unmute_button = button_create(row_0, "", icon_volume, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(unmute_button, "unmute_button");
        lv_subject_add_observer_obj(subject_volume_mute, levels_unmute_button_hidden_binding_cb, unmute_button, NULL);
        lv_obj_add_event_cb(unmute_button, levels_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void levels_mute_button_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_volume_mute) == 1);
}

static void levels_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_volume_mute, 1);
}

static void levels_unmute_button_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_volume_mute) == 0);
}

static void levels_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_volume_mute, 0);
}

