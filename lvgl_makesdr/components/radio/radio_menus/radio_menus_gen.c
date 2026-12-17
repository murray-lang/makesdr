/**
 * @file radio_menus_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "radio_menus_gen.h"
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

static void radio_menus_dismiss_backdrop_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_set_subject_cb(lv_event_t * e);
static void radio_menus_band_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_mode_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_agc_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void radio_menus_levels_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * radio_menus_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_transparent;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_transparent);

        lv_style_set_bg_opa(&style_transparent, 0);
        lv_style_set_border_width(&style_transparent, 0);
        lv_style_set_pad_all(&style_transparent, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "radio_menus_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_clickable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_transparent, 0);
        lv_obj_t * dismiss_backdrop = lv_obj_create(lv_obj_0);
        lv_obj_set_name(dismiss_backdrop, "dismiss_backdrop");
        lv_obj_set_width(dismiss_backdrop, lv_pct(100));
        lv_obj_set_height(dismiss_backdrop, lv_pct(100));
        lv_obj_set_clickable(dismiss_backdrop, true);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_dismiss_backdrop_hidden_binding_cb, dismiss_backdrop, NULL);
        lv_obj_set_style_bg_opa(dismiss_backdrop, 0, 0);
        lv_obj_add_event_cb(dismiss_backdrop, radio_menus_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * band_menu = band_menu_create(lv_obj_0);
        lv_obj_set_name(band_menu, "band_menu");
        lv_obj_set_x(band_menu, MENU_BAND_X);
        lv_obj_set_width(band_menu, 100);
        lv_obj_set_align(band_menu, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_band_menu_hidden_binding_cb, band_menu, NULL);
        lv_subject_add_observer_obj(menu_band_id, radio_menus_band_menu_hidden_binding_cb, band_menu, NULL);

        lv_obj_t * mode_menu = mode_menu_create(lv_obj_0);
        lv_obj_set_name(mode_menu, "mode_menu");
        lv_obj_set_x(mode_menu, MENU_MODE_X);
        lv_obj_set_width(mode_menu, 100);
        lv_obj_set_align(mode_menu, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_mode_menu_hidden_binding_cb, mode_menu, NULL);
        lv_subject_add_observer_obj(menu_mode_id, radio_menus_mode_menu_hidden_binding_cb, mode_menu, NULL);

        lv_obj_t * agc_menu = agc_menu_create(lv_obj_0);
        lv_obj_set_name(agc_menu, "agc_menu");
        lv_obj_set_x(agc_menu, MENU_AGC_X);
        lv_obj_set_width(agc_menu, 110);
        lv_obj_set_align(agc_menu, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_agc_menu_hidden_binding_cb, agc_menu, NULL);
        lv_subject_add_observer_obj(menu_agc_id, radio_menus_agc_menu_hidden_binding_cb, agc_menu, NULL);

        lv_obj_t * levels = levels_create(lv_obj_0);
        lv_obj_set_name(levels, "levels");
        lv_obj_set_width(levels, lv_pct(60));
        lv_obj_set_align(levels, LV_ALIGN_BOTTOM_RIGHT);
        lv_subject_add_observer_obj(active_menu_id, radio_menus_levels_hidden_binding_cb, levels, NULL);
        lv_subject_add_observer_obj(menu_volume_id, radio_menus_levels_hidden_binding_cb, levels, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void radio_menus_dismiss_backdrop_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) == -1);
}

static void radio_menus_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, -1);
}

static void radio_menus_band_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_band_id));
}

static void radio_menus_mode_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_mode_id));
}

static void radio_menus_agc_menu_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_agc_id));
}

static void radio_menus_levels_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(active_menu_id) != lv_subject_get_int(menu_volume_id));
}

