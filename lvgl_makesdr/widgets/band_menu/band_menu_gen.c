/**
 * @file band_menu_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "band_menu_private_gen.h"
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

void band_menu_constructor_hook(lv_obj_t * obj);
void band_menu_destructor_hook(lv_obj_t * obj);
void band_menu_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void band_menu_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void band_menu_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void band_menu_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void band_menu_set_subject_cb(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t band_menu_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = band_menu_constructor,
    .destructor_cb = band_menu_destructor,
    .event_cb = band_menu_event,
    .instance_size = sizeof(band_menu_t),
    .editable = 1,
    .name = "band_menu"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * band_menu_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&band_menu_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void band_menu_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    band_menu_t * widget = (band_menu_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));

        lv_obj_t * band_list = list_create(obj, 0, 0, LV_FLEX_FLOW_COLUMN_WRAP);
        lv_obj_set_name(band_list, "band_list");
        lv_obj_set_width(band_list, lv_pct(100));
        lv_obj_set_height(band_list, 224);
        lv_obj_set_align(band_list, LV_ALIGN_BOTTOM_LEFT);
        widget->band_list = band_list;
        lv_obj_add_style(band_list, &style_screen_dark, 0);
        lv_obj_set_style_enabled(band_list, &style_screen_dark, 0, true);
        lv_obj_add_event_cb(band_list, band_menu_set_subject_cb, LV_EVENT_CLICKED, NULL);

        the_root = obj;
    }
    #endif
    band_menu_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void band_menu_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    band_menu_destructor_hook(obj);
}

static void band_menu_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&band_menu_class, e);
    if(res != LV_RESULT_OK) return;

    band_menu_event_hook(e);
}

static void band_menu_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(active_menu_id, lv_subject_get_int(subject_auto_close_menus) ? -1 : lv_subject_get_int(active_menu_id));
}
