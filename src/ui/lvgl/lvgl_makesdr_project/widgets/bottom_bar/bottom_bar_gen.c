/**
 * @file bottom_bar_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "bottom_bar_private_gen.h"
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

void bottom_bar_constructor_hook(lv_obj_t * obj);
void bottom_bar_destructor_hook(lv_obj_t * obj);
void bottom_bar_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void bottom_bar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void bottom_bar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void bottom_bar_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t bottom_bar_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = bottom_bar_constructor,
    .destructor_cb = bottom_bar_destructor,
    .event_cb = bottom_bar_event,
    .instance_size = sizeof(bottom_bar_t),
    .editable = 1,
    .name = "bottom_bar"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * bottom_bar_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&bottom_bar_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void bottom_bar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    bottom_bar_t * widget = (bottom_bar_t *)obj;
    static lv_style_t style_button;
    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_button);

        lv_style_set_height(&style_button, 30);

        style_inited = true;
    }

    lv_obj_t * the_root = NULL;
    #if LVGL_MAKESDR_PROJECT_CHECK_COMPILE_TARGET(LVGL_MAKESDR_PROJECT_TARGET_ALL)
    if (lvgl_makesdr_project_check_target(LVGL_MAKESDR_PROJECT_TARGET_ALL)) {
        lv_obj_set_width(obj, lv_pct(100));
        lv_obj_set_height(obj, 38);

        lv_obj_add_style(obj, &style_screen_dark, 0);
        lv_obj_set_style_enabled(obj, &style_screen_dark, 0, true);
        lv_obj_t * bottom_bar = column_create(obj, SPACE_SM, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
        lv_obj_set_name(bottom_bar, "bottom_bar");
        lv_obj_set_width(bottom_bar, lv_pct(100));
        lv_obj_set_height(bottom_bar, LV_SIZE_CONTENT);
        widget->bottom_bar = bottom_bar;
        lv_obj_t * row_0 = row_create(bottom_bar, 0, SPACE_SM, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        widget->row_0 = row_0;
        lv_obj_t * settings_button = button_create(row_0, "", icon_settings, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(settings_button, "settings_button");
        widget->settings_button = settings_button;
        lv_obj_add_style(settings_button, &style_button, 0);

        lv_obj_t * band_button = button_create(row_0, "Band", NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(band_button, "band_button");
        widget->band_button = band_button;
        lv_obj_add_style(band_button, &style_button, 0);

        widget->container_0 = container_create(row_0, 8, 0, LV_FLEX_FLOW_COLUMN, 1);

        lv_obj_t * agc_button = button_create(row_0, "AGC", NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(agc_button, "agc_button");
        widget->agc_button = agc_button;
        lv_obj_add_style(agc_button, &style_button, 0);

        lv_obj_t * mode_button = button_create(row_0, "Mode", NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(mode_button, "mode_button");
        widget->mode_button = mode_button;
        lv_obj_add_style(mode_button, &style_button, 0);

        lv_obj_t * volume_button = button_create(row_0, "", icon_volume, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(volume_button, "volume_button");
        widget->volume_button = volume_button;
        lv_obj_add_style(volume_button, &style_button, 0);

        the_root = obj;
    }
    #endif
    bottom_bar_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void bottom_bar_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    bottom_bar_destructor_hook(obj);
}

static void bottom_bar_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&bottom_bar_class, e);
    if(res != LV_RESULT_OK) return;

    bottom_bar_event_hook(e);
}

