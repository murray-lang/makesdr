/**
 * @file spectrum_display.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "spectrum_display_private_gen.h"
#include "../../lvgl_makesdr.h"
#include "../panadapter/panadapter.h"
#include "../waterfall/waterfall.h"

#include <math.h>

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static spectrum_display_state_t * get_state(const lv_obj_t * obj);
static void zero_horizontal_insets(lv_obj_t * obj);
static void apply_cursor(spectrum_display_state_t * state);
static void on_panadapter_value_changed(lv_event_t * e);
static void on_waterfall_value_changed(lv_event_t * e);
static void on_frequency_changed(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void spectrum_display_constructor_hook(lv_obj_t * obj)
{
    spectrum_display_state_t * state = get_state(obj);
    state->panadapter = lv_obj_find_by_name(obj, "spectrum_panadapter");
    state->waterfall = lv_obj_find_by_name(obj, "spectrum_waterfall");

    lv_obj_set_scrollable(obj, false);

    /* Line the chart's plot area up with the waterfall image: both then
     * start at the left edge of this widget and are the same width */
    if(state->panadapter != NULL) {
        zero_horizontal_insets(state->panadapter);
        lv_obj_t * chart = lv_obj_find_by_name(state->panadapter, "panadapter_chart");
        if(chart != NULL) zero_horizontal_insets(chart);
        lv_obj_add_event_cb(state->panadapter, on_panadapter_value_changed, LV_EVENT_VALUE_CHANGED, obj);
    }
    if(state->waterfall != NULL) {
        zero_horizontal_insets(state->waterfall);
        lv_obj_add_event_cb(state->waterfall, on_waterfall_value_changed, LV_EVENT_VALUE_CHANGED, obj);
    }
}

void spectrum_display_destructor_hook(lv_obj_t * obj)
{
    LV_UNUSED(obj);
}

void spectrum_display_event_hook(lv_event_t * e)
{
    LV_UNUSED(e);
}

void spectrum_display_set_spectrum(lv_obj_t * spectrum_display, const uint8_t * bins, uint32_t count,
                                   int64_t centre_hz, uint32_t span_hz)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    if(state == NULL || bins == NULL || count == 0 || span_hz == 0) return;

    bool moved = count != state->count || centre_hz != state->centre_hz || span_hz != state->span_hz;
    state->count = count;
    state->centre_hz = centre_hz;
    state->span_hz = span_hz;

    if(state->panadapter != NULL) panadapter_set_values(state->panadapter, bins, count);
    if(state->waterfall != NULL) waterfall_add_row(state->waterfall, bins, count, centre_hz, span_hz);
    if(moved) apply_cursor(state);
}

void spectrum_display_set_cursor(lv_obj_t * spectrum_display, int64_t frequency_hz)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    if(state == NULL) return;
    state->has_cursor = true;
    state->cursor_hz = frequency_hz;
    apply_cursor(state);
}

void spectrum_display_clear_cursor(lv_obj_t * spectrum_display)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    if(state == NULL) return;
    state->has_cursor = false;
    apply_cursor(state);
}

void spectrum_display_set_passband(lv_obj_t * spectrum_display, int32_t lo_cut_hz, int32_t hi_cut_hz)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    if(state == NULL) return;
    state->has_passband = true;
    state->lo_cut_hz = lo_cut_hz;
    state->hi_cut_hz = hi_cut_hz;
    apply_cursor(state);
}

void spectrum_display_clear_passband(lv_obj_t * spectrum_display)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    if(state == NULL) return;
    state->has_passband = false;
    apply_cursor(state);
}

void spectrum_display_frequency(lv_obj_t * spectrum_display, lv_subject_t * frequency)
{
    if(get_state(spectrum_display) == NULL) return;
    spectrum_display_t * widget = (spectrum_display_t *)spectrum_display;
    if(widget->frequency == frequency) return;

    if(widget->frequency != NULL) lv_obj_remove_from_subject(spectrum_display, widget->frequency);
    widget->frequency = frequency;

    /* Notifies straight away, so the cursor picks up the current value.
     * The observer goes with the widget when it is deleted. */
    if(frequency != NULL) lv_subject_add_observer_obj(frequency, on_frequency_changed, spectrum_display, NULL);
    else spectrum_display_clear_cursor(spectrum_display);
}

int64_t spectrum_display_get_clicked_frequency(const lv_obj_t * spectrum_display)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    return state != NULL ? state->clicked_hz : 0;
}

void spectrum_display_set_waterfall_buffer(lv_obj_t * spectrum_display, void * buffer, uint32_t size)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    if(state != NULL && state->waterfall != NULL) waterfall_set_buffer(state->waterfall, buffer, size);
}

lv_obj_t * spectrum_display_get_panadapter(const lv_obj_t * spectrum_display)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    return state != NULL ? state->panadapter : NULL;
}

lv_obj_t * spectrum_display_get_waterfall(const lv_obj_t * spectrum_display)
{
    spectrum_display_state_t * state = get_state(spectrum_display);
    return state != NULL ? state->waterfall : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static spectrum_display_state_t * get_state(const lv_obj_t * obj)
{
    if(obj == NULL || !lv_obj_check_type(obj, &spectrum_display_class)) return NULL;
    return &((spectrum_display_t *)obj)->state;
}

static void zero_horizontal_insets(lv_obj_t * obj)
{
    lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN);
}

/* Bin of a frequency: bin count/2 is the centre frequency. Limited to
 * -1..count, which is enough to say "off the left/right edge". */
static long frequency_to_bin(const spectrum_display_state_t * state, int64_t frequency_hz)
{
    double hz_per_bin = (double)state->span_hz / (double)state->count;
    long bin = lround((double)(frequency_hz - state->centre_hz) / hz_per_bin) + (long)(state->count / 2);
    if(bin < -1) bin = -1;
    if(bin > (long)state->count) bin = (long)state->count;
    return bin;
}

/* The cursor and the passband around it */
static void apply_cursor(spectrum_display_state_t * state)
{
    if(state->panadapter == NULL) return;

    bool known = state->has_cursor && state->count > 0 && state->span_hz > 0;

    int32_t index = -1;
    if(known) {
        long bin = frequency_to_bin(state, state->cursor_hz);
        if(bin >= 0 && bin < (long)state->count) index = (int32_t)bin;
    }
    panadapter_set_cursor(state->panadapter, index);

    if(known && state->has_passband) {
        panadapter_set_passband(state->panadapter,
                                (int32_t)frequency_to_bin(state, state->cursor_hz + state->lo_cut_hz),
                                (int32_t)frequency_to_bin(state, state->cursor_hz + state->hi_cut_hz));
    }
    else {
        panadapter_clear_passband(state->panadapter);
    }
}

static void on_panadapter_value_changed(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_user_data(e);
    spectrum_display_state_t * state = get_state(obj);
    if(state == NULL || state->count == 0 || state->span_hz == 0) return;

    int32_t index = panadapter_get_clicked_index(state->panadapter);
    if(index < 0) return;

    double hz_per_bin = (double)state->span_hz / (double)state->count;
    state->clicked_hz = state->centre_hz + (int64_t)llround((double)(index - (int32_t)(state->count / 2)) * hz_per_bin);
    lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
}

/* Follows the bound frequency subject; 0 means no frequency yet */
static void on_frequency_changed(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    int32_t hz = lv_subject_get_int(subject);
    if(hz > 0) spectrum_display_set_cursor(obj, hz);
    else spectrum_display_clear_cursor(obj);
}

static void on_waterfall_value_changed(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_user_data(e);
    spectrum_display_state_t * state = get_state(obj);
    if(state == NULL) return;

    state->clicked_hz = waterfall_get_clicked_frequency(state->waterfall);
    lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
}
