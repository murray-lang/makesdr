/**
 * @file frequency_display_small_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "frequency_display_small_private_gen.h"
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

void frequency_display_small_constructor_hook(lv_obj_t * obj);
void frequency_display_small_destructor_hook(lv_obj_t * obj);
void frequency_display_small_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void frequency_display_small_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void frequency_display_small_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void frequency_display_small_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t frequency_display_small_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = frequency_display_small_constructor,
    .destructor_cb = frequency_display_small_destructor,
    .event_cb = frequency_display_small_event,
    .instance_size = sizeof(frequency_display_small_t),
    .editable = 1,
    .name = "frequency_display_small"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * frequency_display_small_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&frequency_display_small_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void frequency_display_small_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    frequency_display_small_t * widget = (frequency_display_small_t *)obj;
    static lv_style_t style_base;
    static lv_style_t container_row;
    static lv_style_t hz_text;
    static lv_style_t khz_text;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&container_row);
        lv_style_init(&hz_text);
        lv_style_init(&khz_text);

        lv_style_set_bg_opa(&style_base, (255 * 100 / 100));
        lv_style_set_bg_color(&style_base, lv_color_hex(0x000000));
        lv_style_set_text_color(&style_base, lv_color_hex(0x0dacf1));
        lv_style_set_layout(&container_row, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&container_row, LV_FLEX_FLOW_ROW);
        lv_style_set_flex_main_place(&container_row, LV_FLEX_ALIGN_START);
        lv_style_set_flex_cross_place(&container_row, LV_FLEX_ALIGN_END);
        lv_style_set_pad_column(&container_row, 2);
        lv_style_set_bg_opa(&container_row, (255 * 100 / 100));
        lv_style_set_bg_color(&container_row, lv_color_hex(0x000000));
        lv_style_set_text_color(&container_row, lv_color_hex(0x0dacf1));
        lv_style_set_text_align(&hz_text, LV_TEXT_ALIGN_LEFT);
        lv_style_set_text_font(&hz_text, roboto_mono_small);
        lv_style_set_translate_y(&hz_text, 2);
        lv_style_set_text_align(&khz_text, LV_TEXT_ALIGN_RIGHT);
        lv_style_set_text_font(&khz_text, roboto_mono_medium);
        lv_style_set_translate_y(&khz_text, 2);

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_PROJECT_CHECK_COMPILE_TARGET(LVGL_MAKESDR_PROJECT_TARGET_ALL)
    if (lvgl_makesdr_project_check_target(LVGL_MAKESDR_PROJECT_TARGET_ALL)) {
        lv_obj_set_width(obj, 135);
        lv_obj_set_height(obj, 22);

        lv_obj_add_style(obj, &container_row, 0);
        lv_obj_t * row_0 = row_create(obj, 0, 0, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        widget->row_0 = row_0;
        lv_obj_t * khz = lv_label_create(row_0);
        lv_obj_set_name(khz, "khz");
        lv_obj_set_width(khz, 100);
        lv_label_set_text(khz, "00000");
        widget->khz = khz;
        lv_obj_add_style(khz, &khz_text, 0);

        lv_obj_t * hz = lv_label_create(row_0);
        lv_obj_set_name(hz, "hz");
        lv_label_set_text(hz, "000");
        widget->hz = hz;
        lv_obj_add_style(hz, &hz_text, 0);

        the_root = obj;
    }
    #endif
    frequency_display_small_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void frequency_display_small_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    frequency_display_small_destructor_hook(obj);
}

static void frequency_display_small_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&frequency_display_small_class, e);
    if(res != LV_RESULT_OK) return;

    frequency_display_small_event_hook(e);
}

