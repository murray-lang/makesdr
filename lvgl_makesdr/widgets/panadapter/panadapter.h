/**
 * @file panadapter.h
 *
 */

#ifndef LVGL_PRO_PANADAPTER_H
#define LVGL_PRO_PANADAPTER_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "panadapter_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Plot spectrum values, one chart point per value
 * @param panadapter   pointer to a panadapter
 * @param values       power per bin 0..255, lowest frequency first
 * @param count        number of values
 */
void panadapter_set_values(lv_obj_t * panadapter, const uint8_t * values, uint32_t count);

/**
 * Point index under the last click. The panadapter sends LV_EVENT_VALUE_CHANGED
 * to itself when a point is clicked.
 * @return the index, or -1 if nothing has been clicked
 */
int32_t panadapter_get_clicked_index(const lv_obj_t * panadapter);

/**
 * Shade the passband between two point indices, e.g. a demodulator's lo-cut
 * and hi-cut. The indices may lie outside the chart; the shading is clipped
 * to it, and hidden if it is entirely outside. It follows resizes and changes
 * to the point count.
 * @param panadapter   pointer to a panadapter
 * @param lo_index     point index of one edge
 * @param hi_index     point index of the other edge
 */
void panadapter_set_passband(lv_obj_t * panadapter, int32_t lo_index, int32_t hi_index);

/** Hide the passband shading */
void panadapter_clear_passband(lv_obj_t * panadapter);

/**********************
 *      MACROS
 **********************/

/* Per-instance state appended to panadapter_t */
#define PANADAPTER_USER_DATA \
    int32_t clicked_index; \
    lv_obj_t * passband_obj; \
    bool has_passband; \
    int32_t passband_lo; \
    int32_t passband_hi;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_PANADAPTER_H*/