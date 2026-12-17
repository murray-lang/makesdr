/**
 * @file button_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "button_gen.h"
#include "../../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/* A string subject needs a value buffer and a previous-value
 * buffer per instance. Mirrors LV_XML_INSTANCE_STRING_LEN in the runtime. */
#ifndef BUTTON_STRING_LEN
    #define BUTTON_STRING_LEN 256
#endif

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * text;
    char text_buf[BUTTON_STRING_LEN];
    char text_prev_buf[BUTTON_STRING_LEN];
} button_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t button_get_instance_event;
static void button_get_instance_cb(lv_event_t * e);
static button_t * button_get_instance(lv_obj_t * obj);
static void button_destroy_instance(button_t * inst);
static void button_delete_cb(lv_event_t * e);
static void button_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void button_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * button_create(lv_obj_t * parent, const char * text, const void * icon, lv_color_t bg_color, lv_color_t text_color, int32_t radius)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_button;
    static lv_style_t style_button_pressed;
    static lv_style_t style_button_icon;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_button);
        lv_style_init(&style_button_pressed);
        lv_style_init(&style_button_icon);

        lv_style_set_pad_hor(&style_button, SPACE_LG);
        lv_style_set_pad_ver(&style_button, SPACE_MD);
        lv_style_set_flex_cross_place(&style_button, LV_FLEX_ALIGN_CENTER);
        lv_style_set_pad_gap(&style_button, SPACE_SM);
        lv_style_set_recolor(&style_button_pressed, COLOR_TRACK);
        lv_style_set_recolor_opa(&style_button_pressed, (255 * 40 / 100));
        lv_style_set_image_recolor_opa(&style_button_icon, (255 * 100 / 100));
        lv_style_set_translate_y(&style_button_icon, -2);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(button_get_instance_event == 0) button_get_instance_event = lv_event_register_id();
    button_t * inst = lv_malloc(sizeof(button_t));
    lv_memzero(inst, sizeof(button_t));
    inst->text = lv_subject_create(LV_SUBJECT_TYPE_STRING);
    lv_subject_set_string_buffer_static(inst->text, inst->text_buf, inst->text_prev_buf, BUTTON_STRING_LEN);
    lv_subject_set_string(inst->text, text);

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "button_#");
        lv_obj_add_event_cb(lv_button_0, button_get_instance_cb, button_get_instance_event, inst);
        lv_obj_set_style_bg_color(lv_button_0, bg_color, 0);
        lv_obj_set_style_text_color(lv_button_0, text_color, 0);
        lv_obj_set_style_radius(lv_button_0, radius, 0);
        lv_obj_set_flex_flow(lv_button_0, LV_FLEX_FLOW_ROW);

        lv_obj_add_style(lv_button_0, &style_button, 0);
        lv_obj_add_style(lv_button_0, &style_button_pressed, LV_STATE_PRESSED);
        lv_obj_t * lv_image_0 = lv_image_create(lv_button_0);
        lv_image_set_src(lv_image_0, icon);
        lv_obj_set_hidden(lv_image_0, !icon);
        lv_obj_set_style_image_recolor(lv_image_0, text_color, 0);
        lv_obj_add_style(lv_image_0, &style_button_icon, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_subject_add_observer_obj(inst->text, button_lv_label_0_text_binding_cb, lv_label_0, inst);
        lv_subject_add_observer_obj(inst->text, button_lv_label_0_hidden_binding_cb, lv_label_0, inst);

        the_root = lv_button_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, button_delete_cb, LV_EVENT_DELETE, inst);
    else button_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void button_set_text(lv_obj_t * obj, const char * text)
{
    button_t * inst = button_get_instance(obj);
    if(inst) lv_subject_set_string(inst->text, text);
}

const char * button_get_text(lv_obj_t * obj)
{
    button_t * inst = button_get_instance(obj);
    return inst ? lv_subject_get_string(inst->text) : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void button_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static button_t * button_get_instance(lv_obj_t * obj)
{
    button_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, button_get_instance_event, &inst);
    }
    return inst;
}

static void button_destroy_instance(button_t * inst)
{
    lv_subject_delete(inst->text);
    lv_free(inst);
}

static void button_delete_cb(lv_event_t * e)
{
    button_destroy_instance(lv_event_get_user_data(e));
}

static void button_lv_label_0_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_label_set_text(obj, lv_subject_get_string(inst->text));
}

static void button_lv_label_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    button_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, ((lv_subject_get_string(inst->text)) == NULL || (lv_subject_get_string(inst->text))[0] == '\0'));
}

