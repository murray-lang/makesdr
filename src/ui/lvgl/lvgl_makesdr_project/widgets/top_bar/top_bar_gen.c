/**
 * @file top_bar_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "top_bar_private_gen.h"
#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif
#include "../../lvgl_makesdr_project.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void top_bar_constructor_hook(lv_obj_t * obj);
void top_bar_destructor_hook(lv_obj_t * obj);
void top_bar_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void top_bar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void top_bar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void top_bar_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t top_bar_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = top_bar_constructor,
    .destructor_cb = top_bar_destructor,
    .event_cb = top_bar_event,
    .instance_size = sizeof(top_bar_t),
    .editable = 1,
    .name = "top_bar"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * top_bar_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&top_bar_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void top_bar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    top_bar_t * widget = (top_bar_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_PROJECT_CHECK_COMPILE_TARGET(LVGL_MAKESDR_PROJECT_TARGET_ALL)
    if (lvgl_makesdr_project_check_target(LVGL_MAKESDR_PROJECT_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, 38);

        lv_obj_add_style(obj, &style_screen_dark, 0);
        lv_obj_set_style_enabled(obj, &style_screen_dark, 0, true);
        lv_obj_t * top_bar = column_create(obj, SPACE_SM, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
        lv_obj_set_name(top_bar, "top_bar");
        lv_obj_set_width(top_bar, lv_pct(100));
        lv_obj_set_height(top_bar, LV_SIZE_CONTENT);
        widget->top_bar = top_bar;
        lv_obj_t * row_0 = row_create(top_bar, 0, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        widget->row_0 = row_0;
        widget->container_0 = container_create(row_0, 8, 0, LV_FLEX_FLOW_COLUMN, 1);

        lv_obj_t * vfo = frequency_display_large_create(row_0);
        lv_obj_set_name(vfo, "vfo");
        widget->vfo = vfo;

        lv_obj_t * centre_frequency = frequency_display_small_create(row_0);
        lv_obj_set_name(centre_frequency, "centre_frequency");
        widget->centre_frequency = centre_frequency;

        the_root = obj;
    }
    #endif
    top_bar_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void top_bar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    top_bar_destructor_hook(obj);
}

static void top_bar_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&top_bar_class, e);
    if(res != LV_RESULT_OK) return;

    top_bar_event_hook(e);
}

