/**
 * @file mode_menu_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "mode_menu_private_gen.h"
#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void mode_menu_constructor_hook(lv_obj_t * obj);
void mode_menu_destructor_hook(lv_obj_t * obj);
void mode_menu_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void mode_menu_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void mode_menu_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void mode_menu_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void mode_menu_set_subject_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t mode_menu_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = mode_menu_constructor,
    .destructor_cb = mode_menu_destructor,
    .event_cb = mode_menu_event,
    .instance_size = sizeof(mode_menu_t),
    .editable = 1,
    .name = "mode_menu"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * mode_menu_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&mode_menu_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void mode_menu_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    mode_menu_t * widget = (mode_menu_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));

        lv_obj_t * mode_list = list_create(obj, 0, 0, LV_FLEX_FLOW_COLUMN_WRAP);
        lv_obj_set_name(mode_list, "mode_list");
        lv_obj_set_width(mode_list, lv_pct(100));
        lv_obj_set_height(mode_list, 224);
        lv_obj_set_align(mode_list, LV_ALIGN_BOTTOM_LEFT);
        widget->mode_list = mode_list;
        lv_obj_add_style(mode_list, &style_screen_dark, 0);
        lv_obj_set_style_enabled(mode_list, &style_screen_dark, 0, true);
        lv_obj_add_event_cb(mode_list, mode_menu_set_subject_cb, LV_EVENT_CLICKED, NULL);

        the_root = obj;
    }
    #endif
    mode_menu_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void mode_menu_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    mode_menu_destructor_hook(obj);
}

static void mode_menu_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&mode_menu_class, e);
    if(res != LV_RESULT_OK) return;

    mode_menu_event_hook(e);
}

static void mode_menu_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(subject_auto_close_menus) ? -1 : lv_subject_get_int(active_menu_id));
}
