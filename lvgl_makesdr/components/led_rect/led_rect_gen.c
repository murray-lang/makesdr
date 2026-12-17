/**
 * @file led_rect_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "led_rect_gen.h"
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <subjects>: one per instance, not settable from outside */
    lv_subject_t * default_width;
    lv_subject_t * default_height;
} led_rect_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static void led_rect_destroy_instance(led_rect_t * inst);
static void led_rect_delete_cb(lv_event_t * e);
static void led_rect_lv_obj_0_width_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void led_rect_lv_obj_0_height_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * led_rect_create(lv_obj_t * parent, bool on, lv_color_t colour_on, lv_color_t colour_off)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_width(&style_base, lv_pct(100));
        lv_style_set_height(&style_base, lv_pct(100));
        lv_style_set_bg_opa(&style_base, (255 * 100 / 100));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    led_rect_t * inst = lv_malloc(sizeof(led_rect_t));
    lv_memzero(inst, sizeof(led_rect_t));
    inst->default_width = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->default_width, 3);
    inst->default_height = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->default_height, 6);

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "led_rect_#");
        lv_subject_add_observer_obj(inst->default_width, led_rect_lv_obj_0_width_binding_cb, lv_obj_0, inst);
        lv_subject_add_observer_obj(inst->default_height, led_rect_lv_obj_0_height_binding_cb, lv_obj_0, inst);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_style_bg_color(lv_obj_1, on ? colour_on : colour_off, 0);
        lv_obj_add_style(lv_obj_1, &style_base, 0);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, led_rect_delete_cb, LV_EVENT_DELETE, inst);
    else led_rect_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void led_rect_destroy_instance(led_rect_t * inst)
{
    lv_subject_delete(inst->default_width);
    lv_subject_delete(inst->default_height);
    lv_free(inst);
}

static void led_rect_delete_cb(lv_event_t * e)
{
    led_rect_destroy_instance(lv_event_get_user_data(e));
}

static void led_rect_lv_obj_0_width_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_rect_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_width(obj, lv_subject_get_int(inst->default_width));
}

static void led_rect_lv_obj_0_height_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    led_rect_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_height(obj, lv_subject_get_int(inst->default_height));
}

