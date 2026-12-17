/**
 * @file waterfall_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "waterfall_private_gen.h"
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

void waterfall_constructor_hook(lv_obj_t * obj);
void waterfall_destructor_hook(lv_obj_t * obj);
void waterfall_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void waterfall_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void waterfall_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void waterfall_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t waterfall_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = waterfall_constructor,
    .destructor_cb = waterfall_destructor,
    .event_cb = waterfall_event,
    .instance_size = sizeof(waterfall_t),
    .editable = 1,
    .name = "waterfall"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * waterfall_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&waterfall_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void waterfall_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    waterfall_t * widget = (waterfall_t *)obj;
    static lv_style_t style_base;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);

        lv_style_set_bg_opa(&style_base, (255 * 100 / 100));
        lv_style_set_bg_color(&style_base, lv_color_hex(0x000000));
        lv_style_set_pad_all(&style_base, 0);
        lv_style_set_border_width(&style_base, 0);
        lv_style_set_radius(&style_base, 0);

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));

        lv_obj_add_style(obj, &style_base, 0);

        the_root = obj;
    }
    #endif
    waterfall_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void waterfall_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    waterfall_destructor_hook(obj);
}

static void waterfall_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&waterfall_class, e);
    if(res != LV_RESULT_OK) return;

    waterfall_event_hook(e);
}

