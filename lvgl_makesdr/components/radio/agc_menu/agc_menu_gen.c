/**
 * @file agc_menu_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "agc_menu_gen.h"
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

static void agc_menu_set_subject_cb(lv_event_t * e);
static void agc_menu_list_item_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void agc_menu_set_subject_cb_2(lv_event_t * e);
static void agc_menu_list_item_1_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void agc_menu_set_subject_cb_3(lv_event_t * e);
static void agc_menu_list_item_2_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void agc_menu_set_subject_cb_4(lv_event_t * e);
static void agc_menu_list_item_3_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void agc_menu_set_subject_cb_5(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * agc_menu_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "agc_menu_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);

        lv_obj_t * agc_list = list_create(lv_obj_0, 0, 0, LV_FLEX_FLOW_COLUMN_WRAP);
        lv_obj_set_name(agc_list, "agc_list");
        lv_obj_set_width(agc_list, lv_pct(100));
        lv_obj_set_height(agc_list, LV_SIZE_CONTENT);
        lv_obj_set_align(agc_list, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_add_style(agc_list, &style_screen_dark, 0);
        lv_obj_set_style_enabled(agc_list, &style_screen_dark, 0, true);
        lv_obj_add_event_cb(agc_list, agc_menu_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t * list_item_0 = list_item_create(agc_list, "Off", "", NULL);
        lv_obj_set_event_bubble(list_item_0, true);
        lv_subject_add_observer_obj(subject_agc_speed, agc_menu_list_item_0_checked_binding_cb, list_item_0, NULL);
        lv_obj_add_event_cb(list_item_0, agc_menu_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * list_item_1 = list_item_create(agc_list, "Slow", "", NULL);
        lv_obj_set_event_bubble(list_item_1, true);
        lv_subject_add_observer_obj(subject_agc_speed, agc_menu_list_item_1_checked_binding_cb, list_item_1, NULL);
        lv_obj_add_event_cb(list_item_1, agc_menu_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * list_item_2 = list_item_create(agc_list, "Medium", "", NULL);
        lv_obj_set_event_bubble(list_item_2, true);
        lv_subject_add_observer_obj(subject_agc_speed, agc_menu_list_item_2_checked_binding_cb, list_item_2, NULL);
        lv_obj_add_event_cb(list_item_2, agc_menu_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * list_item_3 = list_item_create(agc_list, "Fast", "", NULL);
        lv_obj_set_event_bubble(list_item_3, true);
        lv_subject_add_observer_obj(subject_agc_speed, agc_menu_list_item_3_checked_binding_cb, list_item_3, NULL);
        lv_obj_add_event_cb(list_item_3, agc_menu_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void agc_menu_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, -1);
}

static void agc_menu_list_item_0_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_agc_speed) == 0);
}

static void agc_menu_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 0);
}

static void agc_menu_list_item_1_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_agc_speed) == 1);
}

static void agc_menu_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 1);
}

static void agc_menu_list_item_2_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_agc_speed) == 2);
}

static void agc_menu_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 2);
}

static void agc_menu_list_item_3_checked_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_checked(obj, lv_subject_get_int(subject_agc_speed) == 3);
}

static void agc_menu_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_agc_speed, 3);
}

