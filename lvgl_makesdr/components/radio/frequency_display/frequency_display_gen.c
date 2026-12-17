/**
 * @file frequency_display_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "frequency_display_gen.h"
#include "../../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* <variant>: the option index, so a binding can follow it */
    lv_subject_t * size;

    /* <prop bindable="true">: a create() parameter AND an owned subject */
    lv_subject_t * frequency;
} frequency_display_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static uint32_t frequency_display_get_instance_event;
static void frequency_display_get_instance_cb(lv_event_t * e);
static frequency_display_t * frequency_display_get_instance(lv_obj_t * obj);
static void frequency_display_destroy_instance(frequency_display_t * inst);
static void frequency_display_delete_cb(lv_event_t * e);
static lv_style_t * frequency_display_large_size_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_medium_size_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_small_size_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_tiny_size_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_large_text_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_medium_text_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_small_text_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_smaller_text_ref; /* set in create(), read by a binding callback */
static lv_style_t * frequency_display_tiny_text_ref; /* set in create(), read by a binding callback */
static void frequency_display_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_lv_obj_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_lv_obj_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_khz_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_khz_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_khz_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_khz_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_khz_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_hz_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_hz_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_hz_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_hz_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void frequency_display_hz_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * frequency_display_create(lv_obj_t * parent, int32_t frequency, bool show_hz)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t container_row;
    static lv_style_t left_text;
    static lv_style_t right_text;
    static lv_style_t large_text;
    static lv_style_t medium_text;
    static lv_style_t small_text;
    static lv_style_t smaller_text;
    static lv_style_t tiny_text;
    static lv_style_t large_size;
    static lv_style_t medium_size;
    static lv_style_t small_size;
    static lv_style_t tiny_size;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&container_row);
        lv_style_init(&left_text);
        lv_style_init(&right_text);
        lv_style_init(&large_text);
        lv_style_init(&medium_text);
        lv_style_init(&small_text);
        lv_style_init(&smaller_text);
        lv_style_init(&tiny_text);
        lv_style_init(&large_size);
        lv_style_init(&medium_size);
        lv_style_init(&small_size);
        lv_style_init(&tiny_size);

        lv_style_set_bg_opa(&style_base, (255 * 100 / 100));
        lv_style_set_bg_color(&style_base, lv_color_hex(0x000000));
        lv_style_set_text_color(&style_base, lv_color_hex(0x0dacf1));
        lv_style_set_layout(&container_row, LV_LAYOUT_FLEX);
        lv_style_set_flex_flow(&container_row, LV_FLEX_FLOW_ROW);
        lv_style_set_flex_main_place(&container_row, LV_FLEX_ALIGN_START);
        lv_style_set_flex_cross_place(&container_row, LV_FLEX_ALIGN_END);
        lv_style_set_pad_column(&container_row, 2);
        lv_style_set_text_align(&left_text, LV_TEXT_ALIGN_LEFT);
        lv_style_set_text_align(&right_text, LV_TEXT_ALIGN_RIGHT);
        lv_style_set_text_font(&large_text, roboto_mono_large);
        lv_style_set_translate_y(&large_text, 4);
        lv_style_set_text_font(&medium_text, roboto_mono_medium);
        lv_style_set_translate_y(&medium_text, 4);
        lv_style_set_text_font(&small_text, roboto_mono_small);
        lv_style_set_translate_y(&small_text, 4);
        lv_style_set_text_font(&smaller_text, roboto_mono_smaller);
        lv_style_set_translate_y(&smaller_text, 4);
        lv_style_set_text_font(&tiny_text, roboto_mono_tiny);
        lv_style_set_translate_y(&tiny_text, 4);
        lv_style_set_width(&large_size, 165);
        lv_style_set_height(&large_size, 30);
        lv_style_set_width(&medium_size, 135);
        lv_style_set_height(&medium_size, 23);
        lv_style_set_width(&small_size, 108);
        lv_style_set_height(&small_size, 22);
        lv_style_set_width(&tiny_size, 73);
        lv_style_set_height(&tiny_size, 18);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(frequency_display_get_instance_event == 0) frequency_display_get_instance_event = lv_event_register_id();
    frequency_display_t * inst = lv_malloc(sizeof(frequency_display_t));
    lv_memzero(inst, sizeof(frequency_display_t));
    inst->size = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->size, FREQUENCY_DISPLAY_SIZE_SMALL);
    inst->frequency = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(inst->frequency, frequency);

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "frequency_display_#");
        lv_obj_add_event_cb(lv_obj_0, frequency_display_get_instance_cb, frequency_display_get_instance_event, inst);

        lv_obj_add_style(lv_obj_0, &container_row, 0);
        lv_obj_add_style(lv_obj_0, &large_size, 0);
        frequency_display_large_size_ref = &large_size;
        lv_subject_add_observer_obj(inst->size, frequency_display_lv_obj_0_style_enabled_cb, lv_obj_0, inst);
        lv_obj_add_style(lv_obj_0, &medium_size, 0);
        frequency_display_medium_size_ref = &medium_size;
        lv_subject_add_observer_obj(inst->size, frequency_display_lv_obj_0_style_enabled_cb_2, lv_obj_0, inst);
        lv_obj_add_style(lv_obj_0, &small_size, 0);
        frequency_display_small_size_ref = &small_size;
        lv_subject_add_observer_obj(inst->size, frequency_display_lv_obj_0_style_enabled_cb_3, lv_obj_0, inst);
        lv_obj_add_style(lv_obj_0, &tiny_size, 0);
        frequency_display_tiny_size_ref = &tiny_size;
        lv_subject_add_observer_obj(inst->size, frequency_display_lv_obj_0_style_enabled_cb_4, lv_obj_0, inst);
        lv_obj_t * row_0 = row_create(lv_obj_0, 0, 0, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_t * khz = lv_label_create(row_0);
        lv_obj_set_name(khz, "khz");
        lv_obj_set_width(khz, lv_pct(75));
        lv_subject_add_observer_obj(inst->frequency, frequency_display_khz_text_binding_cb, khz, inst);
        lv_obj_add_style(khz, &large_text, 0);
        frequency_display_large_text_ref = &large_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_khz_style_enabled_cb, khz, inst);
        lv_obj_add_style(khz, &medium_text, 0);
        frequency_display_medium_text_ref = &medium_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_khz_style_enabled_cb_2, khz, inst);
        lv_obj_add_style(khz, &small_text, 0);
        frequency_display_small_text_ref = &small_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_khz_style_enabled_cb_3, khz, inst);
        lv_obj_add_style(khz, &smaller_text, 0);
        frequency_display_smaller_text_ref = &smaller_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_khz_style_enabled_cb_4, khz, inst);
        lv_obj_add_style(khz, &right_text, 0);

        lv_obj_t * hz = lv_label_create(row_0);
        lv_obj_set_name(hz, "hz");
        lv_obj_set_hidden(hz, !show_hz);
        lv_subject_add_observer_obj(inst->frequency, frequency_display_hz_text_binding_cb, hz, inst);
        lv_obj_add_style(hz, &medium_text, 0);
        frequency_display_medium_text_ref = &medium_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_hz_style_enabled_cb, hz, inst);
        lv_obj_add_style(hz, &small_text, 0);
        frequency_display_small_text_ref = &small_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_hz_style_enabled_cb_2, hz, inst);
        lv_obj_add_style(hz, &smaller_text, 0);
        frequency_display_smaller_text_ref = &smaller_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_hz_style_enabled_cb_3, hz, inst);
        lv_obj_add_style(hz, &tiny_text, 0);
        frequency_display_tiny_text_ref = &tiny_text;
        lv_subject_add_observer_obj(inst->size, frequency_display_hz_style_enabled_cb_4, hz, inst);
        lv_obj_add_style(hz, &left_text, 0);

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, frequency_display_delete_cb, LV_EVENT_DELETE, inst);
    else frequency_display_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

void frequency_display_set_size(lv_obj_t * obj, frequency_display_size_t size)
{
    frequency_display_t * inst = frequency_display_get_instance(obj);
    if(inst) lv_subject_set_int(inst->size, size);
}

frequency_display_size_t frequency_display_get_size(lv_obj_t * obj)
{
    frequency_display_t * inst = frequency_display_get_instance(obj);
    return inst ? (frequency_display_size_t)lv_subject_get_int(inst->size) : (frequency_display_size_t)0;
}

void frequency_display_set_frequency(lv_obj_t * obj, int32_t frequency)
{
    frequency_display_t * inst = frequency_display_get_instance(obj);
    if(inst) lv_subject_set_int(inst->frequency, frequency);
}

int32_t frequency_display_get_frequency(lv_obj_t * obj)
{
    frequency_display_t * inst = frequency_display_get_instance(obj);
    return inst ? (int32_t)lv_subject_get_int(inst->frequency) : (int32_t)0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void frequency_display_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static frequency_display_t * frequency_display_get_instance(lv_obj_t * obj)
{
    frequency_display_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, frequency_display_get_instance_event, &inst);
    }
    return inst;
}

static void frequency_display_destroy_instance(frequency_display_t * inst)
{
    lv_subject_delete(inst->size);
    lv_subject_delete(inst->frequency);
    lv_free(inst);
}

static void frequency_display_delete_cb(lv_event_t * e)
{
    frequency_display_destroy_instance(lv_event_get_user_data(e));
}

static void frequency_display_lv_obj_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_large_size_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_LARGE);
}

static void frequency_display_lv_obj_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_medium_size_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_MEDIUM);
}

static void frequency_display_lv_obj_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_small_size_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_SMALL);
}

static void frequency_display_lv_obj_0_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_tiny_size_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_TINY);
}

static void frequency_display_khz_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d", (int)(lv_subject_get_int(inst->frequency)/1000));
    lv_label_set_text(obj, eval_buf_1);
}

static void frequency_display_khz_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_large_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_LARGE);
}

static void frequency_display_khz_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_medium_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_MEDIUM);
}

static void frequency_display_khz_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_small_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_SMALL);
}

static void frequency_display_khz_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_smaller_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_TINY);
}

static void frequency_display_hz_text_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    char eval_buf_1[LV_XML_EVAL_STRING_BUF_SIZE];
    lv_snprintf(eval_buf_1, sizeof(eval_buf_1), "%d%d%d", (int)(((lv_subject_get_int(inst->frequency) % 1000) / 100)), (int)(((lv_subject_get_int(inst->frequency) % 100) / 10)), (int)((lv_subject_get_int(inst->frequency) % 10)));
    lv_label_set_text(obj, eval_buf_1);
}

static void frequency_display_hz_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_medium_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_LARGE);
}

static void frequency_display_hz_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_small_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_MEDIUM);
}

static void frequency_display_hz_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_smaller_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_SMALL);
}

static void frequency_display_hz_style_enabled_cb_4(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    frequency_display_t * inst = lv_observer_get_user_data(observer);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, frequency_display_tiny_text_ref, 0, lv_subject_get_int(inst->size) == FREQUENCY_DISPLAY_SIZE_TINY);
}

