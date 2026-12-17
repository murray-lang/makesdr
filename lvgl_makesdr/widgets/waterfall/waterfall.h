/**
 * @file waterfall.h
 *
 * Scrolling spectrum waterfall. Each call to waterfall_add_row() pushes one
 * line of spectrum bins (0..255, display order: lowest frequency first) in at
 * the top and scrolls the history down.
 *
 * Pixels are stored as an LV_COLOR_FORMAT_I8 image: one byte per pixel, which
 * is the bin value itself, plus a 256-entry ARGB palette. LVGL converts it
 * line by line while drawing, so the waterfall costs width * height + 1 KB
 * however deep the display's colour format is.
 *
 * Storage is either allocated with lv_malloc() when the widget is sized, or
 * supplied by the application with waterfall_set_buffer() (e.g. to put it in
 * external SDRAM rather than the LVGL heap).
 *
 * Retuning with an unchanged span shifts the history sideways so old signals
 * stay at their frequency; a span change clears it.
 *
 * Clicking sends LV_EVENT_VALUE_CHANGED; read the frequency under the click
 * with waterfall_get_clicked_frequency().
 */

#ifndef LVGL_PRO_WATERFALL_H
#define LVGL_PRO_WATERFALL_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "waterfall_gen.h"

/*********************
 *      DEFINES
 *********************/

#define WATERFALL_PALETTE_SIZE  256
#define WATERFALL_PALETTE_BYTES (WATERFALL_PALETTE_SIZE * sizeof(lv_color32_t))

/** Bytes needed by waterfall_set_buffer() for a width x height waterfall,
 *  including slack to align the start of the buffer */
#define WATERFALL_BUFFER_SIZE(width, height) \
    (WATERFALL_PALETTE_BYTES + (uint32_t)(width) * (uint32_t)(height) + LV_DRAW_BUF_ALIGN)

/**********************
 *      TYPEDEFS
 **********************/

/** A gradient stop. Position 0 is the weakest signal, 255 the strongest. */
typedef struct {
    uint8_t position;
    lv_color_t color;
} waterfall_color_stop_t;

/** Per-instance state, embedded in waterfall_t through WATERFALL_USER_DATA */
typedef struct {
    lv_image_dsc_t image;           /* I8 descriptor over `pixels` */
    uint8_t * pixels;               /* aligned: palette, then width * rows indices */
    void * owned;                   /* lv_malloc()'d block, NULL if the caller's */
    void * user_buffer;             /* from waterfall_set_buffer(), or NULL */
    uint32_t user_buffer_size;
    uint16_t width;                 /* image size actually in use */
    uint16_t rows;
    lv_color32_t palette[WATERFALL_PALETTE_SIZE];

    bool has_history;
    uint32_t span_hz;
    double start_hz;                /* frequency at the left edge of the newest row */
    int64_t clicked_hz;
} waterfall_state_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Push one line of spectrum in at the top
 * @param waterfall   pointer to a waterfall
 * @param bins        power per bin 0..255, lowest frequency first
 * @param count       number of bins (need not match the pixel width)
 * @param centre_hz   frequency at the centre of the line
 * @param span_hz     frequency range covered by the line, e.g. the IQ sample rate
 */
void waterfall_add_row(lv_obj_t * waterfall, const uint8_t * bins, uint32_t count,
                       int64_t centre_hz, uint32_t span_hz);

/** Erase the history */
void waterfall_clear(lv_obj_t * waterfall);

/**
 * Use caller-owned storage instead of lv_malloc(). It must stay valid for the
 * life of the widget. If it is too small for the widget's content area only
 * as many rows as fit are shown. Pass NULL to go back to lv_malloc().
 * @param buffer   storage, any alignment
 * @param size     bytes; see WATERFALL_BUFFER_SIZE()
 */
void waterfall_set_buffer(lv_obj_t * waterfall, void * buffer, uint32_t size);

/**
 * Build the palette from gradient stops (ascending position). The default is
 * black, blue, cyan, green, yellow, red, white.
 */
void waterfall_set_gradient(lv_obj_t * waterfall, const waterfall_color_stop_t * stops, uint32_t count);

/** Set all 256 palette entries directly */
void waterfall_set_palette(lv_obj_t * waterfall, const lv_color32_t * palette);

/** Frequency under the last click, or 0 if there was nothing to click on */
int64_t waterfall_get_clicked_frequency(const lv_obj_t * waterfall);

/**********************
 *      MACROS
 **********************/

#define WATERFALL_USER_DATA waterfall_state_t state;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_WATERFALL_H*/
