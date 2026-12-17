/**
 * @file panadapter.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "panadapter_private_gen.h"
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void apply_passband(panadapter_t * widget);
static void on_chart_size_changed(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void panadapter_constructor_hook(lv_obj_t * obj)
{
    panadapter_t * widget = (panadapter_t *)obj;
    widget->clicked_index = -1;
    widget->has_passband = false;
    widget->passband_lo = 0;
    widget->passband_hi = 0;

    /* Declared in panadapter.xml as a child of the chart */
    widget->passband_obj = lv_obj_find_by_name(widget->panadapter_chart, "passband_overlay");
    lv_obj_add_event_cb(widget->panadapter_chart, on_chart_size_changed, LV_EVENT_SIZE_CHANGED, obj);
}

void panadapter_destructor_hook(lv_obj_t * obj)
{
    LV_UNUSED(obj);
}

void panadapter_event_hook(lv_event_t * e)
{
    LV_UNUSED(e);
}

void panadapter_set_values(lv_obj_t * panadapter, const uint8_t * values, uint32_t count)
{
    if(panadapter == NULL || values == NULL || count == 0) return;

    panadapter_t * widget = (panadapter_t *)panadapter;
    lv_obj_t * chart = widget->panadapter_chart;

    lv_chart_series_t * series = lv_chart_get_series_next(chart, NULL);
    if(series == NULL) return;

    /* Resize the chart's point count to match the number of values */
    bool recount = lv_chart_get_point_count(chart) != count;
    lv_chart_set_point_count(chart, count);
    if(recount) apply_passband(widget);

    for(uint32_t i = 0; i < count; i++) {
        lv_chart_set_value_by_id(chart, series, i, (int32_t)values[i]);
    }
    lv_chart_refresh(chart);
}

void panadapter_set_bins(lv_obj_t * panadapter, const void * bins)
{
    if(lv_image_src_get_type(bins) != LV_IMAGE_SRC_VARIABLE) return;

    const lv_image_dsc_t * dsc = (const lv_image_dsc_t *)bins;
    panadapter_set_values(panadapter, dsc->data, dsc->data_size);
}

void panadapter_set_cursor(lv_obj_t * panadapter, int32_t cursor)
{
    panadapter_t * widget = (panadapter_t *)panadapter;
    lv_obj_t * chart = widget->panadapter_chart;

    /* The cursor is declared in panadapter.xml (<lv_chart-cursor>) */
    lv_chart_cursor_t * chart_cursor = widget->lv_chart_cursor_0;

    if(cursor >= 0) {
        lv_chart_series_t * series = lv_chart_get_series_next(chart, NULL);
        lv_chart_set_cursor_point(chart, chart_cursor, series, cursor);
    }
    else {
        lv_chart_set_cursor_point(chart, chart_cursor, NULL, LV_CHART_POINT_NONE);
    }
}

void panadapter_set_passband(lv_obj_t * panadapter, int32_t lo_index, int32_t hi_index)
{
    if(panadapter == NULL || !lv_obj_check_type(panadapter, &panadapter_class)) return;
    panadapter_t * widget = (panadapter_t *)panadapter;

    if(widget->has_passband && widget->passband_lo == lo_index && widget->passband_hi == hi_index) return;
    widget->has_passband = true;
    widget->passband_lo = lo_index;
    widget->passband_hi = hi_index;
    apply_passband(widget);
}

void panadapter_clear_passband(lv_obj_t * panadapter)
{
    if(panadapter == NULL || !lv_obj_check_type(panadapter, &panadapter_class)) return;
    panadapter_t * widget = (panadapter_t *)panadapter;

    if(!widget->has_passband) return;
    widget->has_passband = false;
    apply_passband(widget);
}

int32_t panadapter_get_clicked_index(const lv_obj_t * panadapter)
{
    if(panadapter == NULL || !lv_obj_check_type(panadapter, &panadapter_class)) return -1;
    return ((const panadapter_t *)panadapter)->clicked_index;
}

void on_panadapter_clicked(lv_event_t * e)
{
    lv_obj_t * chart = lv_event_get_target_obj(e);
    uint32_t pressed_id = lv_chart_get_pressed_point(chart);

    if(pressed_id == LV_CHART_POINT_NONE) {
        return;
    }

    /* Get the single series on the chart */
    lv_chart_series_t * ser = lv_chart_get_series_next(chart, NULL);
    if(ser == NULL) {
        return;
    }

    /* Account for circular update mode offset (0 in default shift mode) */
    uint32_t start = lv_chart_get_x_start_point(chart, ser);
    uint32_t count = lv_chart_get_point_count(chart);
    uint32_t series_idx = (start + pressed_id) % count;

    /* Per instance: tell whoever is listening on this panadapter */
    lv_obj_t * panadapter = lv_obj_get_parent(chart);
    if(panadapter != NULL && lv_obj_check_type(panadapter, &panadapter_class)) {
        ((panadapter_t *)panadapter)->clicked_index = (int32_t)series_idx;
        lv_obj_send_event(panadapter, LV_EVENT_VALUE_CHANGED, NULL);
    }

    /* Project-wide subject, kept for existing observers */
    lv_subject_set_int(panadapter_clicked_index, (int32_t)series_idx);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* x of a point index, as lv_chart lays out a line chart; relative to the
 * chart's content area, which is also what positions its children */
static int32_t index_to_x(int32_t index, int32_t width, uint32_t point_count)
{
    return (int32_t)(((int64_t)width * index) / (int64_t)(point_count - 1));
}

static void apply_passband(panadapter_t * widget)
{
    lv_obj_t * overlay = widget->passband_obj;
    if(overlay == NULL) return;

    lv_obj_t * chart = widget->panadapter_chart;
    uint32_t count = lv_chart_get_point_count(chart);
    int32_t lo = LV_MIN(widget->passband_lo, widget->passband_hi);
    int32_t hi = LV_MAX(widget->passband_lo, widget->passband_hi);

    /* Hidden unless some of it is on the chart */
    if(!widget->has_passband || count < 2 || hi < 0 || lo > (int32_t)count - 1) {
        lv_obj_add_flag(overlay, LV_OBJ_FLAG_HIDDEN);
        return;
    }

    int32_t width = lv_obj_get_content_width(chart);
    int32_t x1 = index_to_x(LV_MAX(lo, 0), width, count);
    int32_t x2 = index_to_x(LV_MIN(hi, (int32_t)count - 1), width, count);

    lv_obj_set_x(overlay, x1);
    lv_obj_set_width(overlay, LV_MAX(x2 - x1, 1));   /* at least a line when narrower than a pixel */
    lv_obj_remove_flag(overlay, LV_OBJ_FLAG_HIDDEN);
}

static void on_chart_size_changed(lv_event_t * e)
{
    apply_passband((panadapter_t *)lv_event_get_user_data(e));
}