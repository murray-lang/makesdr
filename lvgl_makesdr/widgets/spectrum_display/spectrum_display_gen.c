/**
 * @file spectrum_display_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "spectrum_display_private_gen.h"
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

void spectrum_display_constructor_hook(lv_obj_t * obj);
void spectrum_display_destructor_hook(lv_obj_t * obj);
void spectrum_display_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void spectrum_display_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void spectrum_display_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void spectrum_display_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t spectrum_display_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = spectrum_display_constructor,
    .destructor_cb = spectrum_display_destructor,
    .event_cb = spectrum_display_event,
    .instance_size = sizeof(spectrum_display_t),
    .editable = 1,
    .name = "spectrum_display"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * spectrum_display_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&spectrum_display_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void spectrum_display_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    spectrum_display_t * widget = (spectrum_display_t *)obj;

    static bool style_inited = false;

    if (!style_inited) {

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, lv_pct(100));
        lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(obj, 0, 0);
        lv_obj_set_style_pad_row(obj, 1, 0);
        lv_obj_set_style_border_width(obj, 0, 0);
        lv_obj_set_style_radius(obj, 0, 0);
        lv_obj_set_style_bg_opa(obj, 0, 0);

        lv_obj_t * spectrum_panadapter = panadapter_create(obj);
        lv_obj_set_name(spectrum_panadapter, "spectrum_panadapter");
        lv_obj_set_width(spectrum_panadapter, lv_pct(100));
        lv_obj_set_height(spectrum_panadapter, 0);
        lv_obj_set_flex_grow(spectrum_panadapter, 1);
        widget->spectrum_panadapter = spectrum_panadapter;

        lv_obj_t * spectrum_waterfall = waterfall_create(obj);
        lv_obj_set_name(spectrum_waterfall, "spectrum_waterfall");
        lv_obj_set_width(spectrum_waterfall, lv_pct(100));
        lv_obj_set_height(spectrum_waterfall, 0);
        lv_obj_set_flex_grow(spectrum_waterfall, 1);
        widget->spectrum_waterfall = spectrum_waterfall;

        the_root = obj;
    }
    #endif
    spectrum_display_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void spectrum_display_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    spectrum_display_destructor_hook(obj);
}

static void spectrum_display_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&spectrum_display_class, e);
    if(res != LV_RESULT_OK) return;

    spectrum_display_event_hook(e);
}

