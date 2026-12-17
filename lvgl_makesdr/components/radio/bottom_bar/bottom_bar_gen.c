/**
 * @file bottom_bar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "bottom_bar_gen.h"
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

static void bottom_bar_band_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_set_subject_cb(lv_event_t * e);
static void bottom_bar_set_subject_cb_2(lv_event_t * e);
static void bottom_bar_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_lv_label_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_lv_label_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_lv_label_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_mode_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void bottom_bar_set_subject_cb_3(lv_event_t * e);
static void bottom_bar_set_subject_cb_4(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * bottom_bar_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_button;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_button);

        lv_style_set_height(&style_button, 30);
        lv_style_set_width(&style_button, LV_SIZE_CONTENT);
        lv_style_set_pad_hor(&style_button, 11);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "bottom_bar_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 38);

        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_style_pad_all(lv_obj_1, SPACE_SM, 0);
        lv_obj_add_style(lv_obj_1, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_1, &style_screen_dark, 0, true);
        lv_obj_t * settings_button = button_create(lv_obj_1, "", icon_settings, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(settings_button, "settings_button");
        lv_obj_set_x(settings_button, MENU_SETTINGS_X);
        lv_obj_add_style(settings_button, &style_button, 0);

        lv_obj_t * band_button = button_create(lv_obj_1, lv_subject_get_string(subject_band), NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(band_button, "band_button");
        lv_obj_set_x(band_button, lv_pct(9));
        lv_subject_add_observer_obj(subject_band, bottom_bar_band_button_text_binding_cb, band_button, NULL);
        lv_obj_add_style(band_button, &style_button, 0);
        lv_obj_add_event_cb(band_button, bottom_bar_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * agc_button = button_create(lv_obj_1, "", NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(agc_button, "agc_button");
        lv_obj_set_x(agc_button, MENU_AGC_X);
        lv_obj_add_style(agc_button, &style_button, 0);
        lv_obj_add_event_cb(agc_button, bottom_bar_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_label_0 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_0, "Off");
        lv_subject_add_observer_obj(subject_agc_speed, bottom_bar_lv_label_0_hidden_binding_cb, lv_label_0, NULL);

        lv_obj_t * lv_label_1 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_1, "Slow");
        lv_subject_add_observer_obj(subject_agc_speed, bottom_bar_lv_label_1_hidden_binding_cb, lv_label_1, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_2, "Med");
        lv_subject_add_observer_obj(subject_agc_speed, bottom_bar_lv_label_2_hidden_binding_cb, lv_label_2, NULL);

        lv_obj_t * lv_label_3 = lv_label_create(agc_button);
        lv_label_set_text(lv_label_3, "Fast");
        lv_subject_add_observer_obj(subject_agc_speed, bottom_bar_lv_label_3_hidden_binding_cb, lv_label_3, NULL);

        lv_obj_t * mode_button = button_create(lv_obj_1, lv_subject_get_string(subject_mode), NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(mode_button, "mode_button");
        lv_obj_set_x(mode_button, MENU_MODE_X);
        lv_subject_add_observer_obj(subject_mode, bottom_bar_mode_button_text_binding_cb, mode_button, NULL);
        lv_obj_add_style(mode_button, &style_button, 0);
        lv_obj_add_event_cb(mode_button, bottom_bar_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * volume_button = button_create(lv_obj_1, "", icon_volume, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(volume_button, "volume_button");
        lv_obj_set_x(volume_button, MENU_VOLUME_X);
        lv_obj_add_style(volume_button, &style_button, 0);
        lv_obj_add_event_cb(volume_button, bottom_bar_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void bottom_bar_band_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    button_set_text(obj, lv_subject_get_string(subject_band));
}

static void bottom_bar_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_band_id));
}

static void bottom_bar_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_agc_id));
}

static void bottom_bar_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_agc_speed) != 0);
}

static void bottom_bar_lv_label_1_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_agc_speed) != 1);
}

static void bottom_bar_lv_label_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_agc_speed) != 2);
}

static void bottom_bar_lv_label_3_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_agc_speed) != 3);
}

static void bottom_bar_mode_button_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    button_set_text(obj, lv_subject_get_string(subject_mode));
}

static void bottom_bar_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_mode_id));
}

static void bottom_bar_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(menu_volume_id));
}

