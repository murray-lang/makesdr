/**
 * @file spectrum_display.h
 *
 * A panadapter stacked over a waterfall, kept horizontally aligned and fed
 * from one call per spectrum frame. Clicking either sends
 * LV_EVENT_VALUE_CHANGED; read the frequency with
 * spectrum_display_get_clicked_frequency().
 *
 * The panadapter and waterfall are also usable on their own; this widget
 * only aggregates them.
 */

#ifndef LVGL_PRO_SPECTRUM_DISPLAY_H
#define LVGL_PRO_SPECTRUM_DISPLAY_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "spectrum_display_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/** Per-instance state, embedded through SPECTRUM_DISPLAY_USER_DATA */
typedef struct {
    lv_obj_t * panadapter;
    lv_obj_t * waterfall;
    uint32_t count;             /* bins in the last frame */
    int64_t centre_hz;
    uint32_t span_hz;
    bool has_cursor;
    int64_t cursor_hz;
    bool has_passband;
    int32_t lo_cut_hz;          /* relative to cursor_hz */
    int32_t hi_cut_hz;
    int64_t clicked_hz;
} spectrum_display_state_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Show one spectrum frame on the panadapter and push it onto the waterfall
 * @param bins        power per bin 0..255, lowest frequency first
 * @param count       number of bins
 * @param centre_hz   frequency at the centre of the frame
 * @param span_hz     frequency range covered by the frame, e.g. the IQ sample rate
 */
void spectrum_display_set_spectrum(lv_obj_t * spectrum_display, const uint8_t * bins, uint32_t count,
                                   int64_t centre_hz, uint32_t span_hz);

/** Show the cursor at a frequency; hidden while it is outside the span.
 *  A subject bound to the `frequency` prop also drives this. */
void spectrum_display_set_cursor(lv_obj_t * spectrum_display, int64_t frequency_hz);

/** Hide the cursor */
void spectrum_display_clear_cursor(lv_obj_t * spectrum_display);

/**
 * Shade the demodulator passband on the panadapter. It moves with the cursor
 * and is hidden with it.
 * @param lo_cut_hz   lower edge, relative to the cursor frequency (e.g. -2700 for LSB)
 * @param hi_cut_hz   upper edge, relative to the cursor frequency
 */
void spectrum_display_set_passband(lv_obj_t * spectrum_display, int32_t lo_cut_hz, int32_t hi_cut_hz);

/** Hide the passband shading */
void spectrum_display_clear_passband(lv_obj_t * spectrum_display);

/** Frequency under the last click on either part, or 0 */
int64_t spectrum_display_get_clicked_frequency(const lv_obj_t * spectrum_display);

/** Caller-owned waterfall storage; see waterfall_set_buffer() */
void spectrum_display_set_waterfall_buffer(lv_obj_t * spectrum_display, void * buffer, uint32_t size);

/** The parts, e.g. for styling or waterfall_set_gradient() */
lv_obj_t * spectrum_display_get_panadapter(const lv_obj_t * spectrum_display);
lv_obj_t * spectrum_display_get_waterfall(const lv_obj_t * spectrum_display);

/**********************
 *      MACROS
 **********************/

#define SPECTRUM_DISPLAY_USER_DATA spectrum_display_state_t state;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPECTRUM_DISPLAY_H*/
