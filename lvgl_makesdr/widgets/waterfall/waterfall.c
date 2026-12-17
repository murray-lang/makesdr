/**
 * @file waterfall.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "waterfall_private_gen.h"
#include "../../lvgl_makesdr.h"

#include <math.h>
#include <string.h>

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static waterfall_state_t * get_state(const lv_obj_t * obj);
static void build_gradient(lv_color32_t * palette, const waterfall_color_stop_t * stops, uint32_t count);
static void update_storage(lv_obj_t * obj);
static void release_storage(waterfall_state_t * state);
static uint8_t * indices(const waterfall_state_t * state);
static void erase(waterfall_state_t * state);
static void align_history(waterfall_state_t * state, double start_hz, uint32_t span_hz);
static void shift_columns(waterfall_state_t * state, int32_t shift);
static void render_row(const waterfall_state_t * state, const uint8_t * bins, uint32_t count,
                       double start_hz, uint32_t span_hz, uint8_t * row);
static void refresh(lv_obj_t * obj);
static void draw(lv_obj_t * obj, lv_event_t * e);
static void handle_click(lv_obj_t * obj);

/**********************
 *  STATIC VARIABLES
 **********************/

/* Black -> blue -> cyan -> green -> yellow -> red -> white, the usual SDR look */
static const waterfall_color_stop_t default_gradient[] = {
    {   0, LV_COLOR_MAKE(0x00, 0x00, 0x00) },
    {  38, LV_COLOR_MAKE(0x00, 0x00, 0x8c) },
    {  89, LV_COLOR_MAKE(0x00, 0xa0, 0xff) },
    { 128, LV_COLOR_MAKE(0x00, 0xdc, 0x3c) },
    { 166, LV_COLOR_MAKE(0xff, 0xe6, 0x00) },
    { 217, LV_COLOR_MAKE(0xff, 0x28, 0x00) },
    { 255, LV_COLOR_MAKE(0xff, 0xff, 0xff) },
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void waterfall_constructor_hook(lv_obj_t * obj)
{
    waterfall_state_t * state = get_state(obj);
    /* The instance is zeroed on creation; only non-zero defaults here */
    build_gradient(state->palette, default_gradient,
                   sizeof(default_gradient) / sizeof(default_gradient[0]));

    /* A drag on the waterfall should not scroll it */
    lv_obj_set_scrollable(obj, false);
}

void waterfall_destructor_hook(lv_obj_t * obj)
{
    release_storage(get_state(obj));
}

void waterfall_event_hook(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target_obj(e);

    switch(lv_event_get_code(e)) {
        case LV_EVENT_SIZE_CHANGED:
        case LV_EVENT_STYLE_CHANGED:    /* padding changes the content area */
            update_storage(obj);
            break;
        case LV_EVENT_DRAW_MAIN:
            draw(obj, e);
            break;
        case LV_EVENT_CLICKED:
            handle_click(obj);
            break;
        default:
            break;
    }
}

void waterfall_add_row(lv_obj_t * waterfall, const uint8_t * bins, uint32_t count,
                       int64_t centre_hz, uint32_t span_hz)
{
    waterfall_state_t * state = get_state(waterfall);
    if(state == NULL || state->rows == 0 || bins == NULL || count == 0 || span_hz == 0) return;

    double start_hz = (double)centre_hz - (double)span_hz / 2.0;
    align_history(state, start_hz, span_hz);

    /* Scroll down one row; row 0 is then overwritten */
    uint8_t * pixels = indices(state);
    memmove(pixels + state->width, pixels, (size_t)(state->rows - 1) * state->width);
    render_row(state, bins, count, start_hz, span_hz, pixels);

    refresh(waterfall);
}

void waterfall_clear(lv_obj_t * waterfall)
{
    waterfall_state_t * state = get_state(waterfall);
    if(state == NULL) return;
    erase(state);
    refresh(waterfall);
}

void waterfall_set_buffer(lv_obj_t * waterfall, void * buffer, uint32_t size)
{
    waterfall_state_t * state = get_state(waterfall);
    if(state == NULL) return;

    release_storage(state);
    state->user_buffer = buffer;
    state->user_buffer_size = buffer != NULL ? size : 0;
    update_storage(waterfall);
}

void waterfall_set_gradient(lv_obj_t * waterfall, const waterfall_color_stop_t * stops, uint32_t count)
{
    waterfall_state_t * state = get_state(waterfall);
    if(state == NULL || stops == NULL || count == 0) return;

    build_gradient(state->palette, stops, count);
    if(state->pixels != NULL) {
        lv_memcpy(state->pixels, state->palette, WATERFALL_PALETTE_BYTES);
    }
    refresh(waterfall);
}

void waterfall_set_palette(lv_obj_t * waterfall, const lv_color32_t * palette)
{
    waterfall_state_t * state = get_state(waterfall);
    if(state == NULL || palette == NULL) return;

    lv_memcpy(state->palette, palette, WATERFALL_PALETTE_BYTES);
    if(state->pixels != NULL) {
        lv_memcpy(state->pixels, state->palette, WATERFALL_PALETTE_BYTES);
    }
    refresh(waterfall);
}

int64_t waterfall_get_clicked_frequency(const lv_obj_t * waterfall)
{
    waterfall_state_t * state = get_state(waterfall);
    return state != NULL ? state->clicked_hz : 0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static waterfall_state_t * get_state(const lv_obj_t * obj)
{
    if(obj == NULL || !lv_obj_check_type(obj, &waterfall_class)) return NULL;
    return &((waterfall_t *)obj)->state;
}

static void build_gradient(lv_color32_t * palette, const waterfall_color_stop_t * stops, uint32_t count)
{
    uint32_t next = 0;
    for(uint32_t level = 0; level < WATERFALL_PALETTE_SIZE; level++) {
        while(next < count && stops[next].position < level) next++;

        lv_color_t c;
        if(next == 0) {
            c = stops[0].color;
        }
        else if(next == count) {
            c = stops[count - 1].color;
        }
        else {
            const waterfall_color_stop_t * a = &stops[next - 1];
            const waterfall_color_stop_t * b = &stops[next];
            uint32_t span = (uint32_t)(b->position - a->position);
            /* lv_color_mix() weights its first argument by mix / 255 */
            lv_opa_t mix = span > 0 ? (lv_opa_t)(((level - a->position) * 255U) / span) : 255;
            c = lv_color_mix(b->color, a->color, mix);
        }
        palette[level] = lv_color32_make(c.red, c.green, c.blue, 0xff);
    }
}

/* (Re)size the image to the content area, within whatever storage is available */
static void update_storage(lv_obj_t * obj)
{
    waterfall_state_t * state = get_state(obj);
    if(state == NULL) return;

    lv_area_t content;
    lv_obj_get_content_coords(obj, &content);
    int32_t w = lv_area_get_width(&content);
    int32_t h = lv_area_get_height(&content);
    if(w <= 0 || h <= 0) {
        w = 0;
        h = 0;
    }
    if(w > UINT16_MAX) w = UINT16_MAX;
    if(h > UINT16_MAX) h = UINT16_MAX;

    uint8_t * pixels = NULL;
    uint32_t rows = 0;

    if(w > 0 && state->user_buffer != NULL) {
        uintptr_t raw = (uintptr_t)state->user_buffer;
        uintptr_t aligned = (raw + LV_DRAW_BUF_ALIGN - 1) & ~(uintptr_t)(LV_DRAW_BUF_ALIGN - 1);
        uint32_t slack = (uint32_t)(aligned - raw);
        if(state->user_buffer_size > slack + WATERFALL_PALETTE_BYTES) {
            rows = (state->user_buffer_size - slack - WATERFALL_PALETTE_BYTES) / (uint32_t)w;
            if(rows > (uint32_t)h) rows = (uint32_t)h;
        }
        if(rows == 0) {
            LV_LOG_WARN("waterfall buffer of %" LV_PRIu32 " bytes is too small for %" LV_PRId32 " columns",
                        state->user_buffer_size, w);
        }
        else {
            pixels = (uint8_t *)aligned;
        }
    }
    else if(w > 0) {
        if(state->owned != NULL && state->width == (uint16_t)w && state->rows == (uint16_t)h) {
            return;     /* already the right size */
        }
        release_storage(state);
        state->owned = lv_malloc(WATERFALL_BUFFER_SIZE(w, h));
        if(state->owned == NULL) {
            LV_LOG_WARN("no memory for a %" LV_PRId32 " x %" LV_PRId32 " waterfall; see waterfall_set_buffer()",
                        w, h);
        }
        else {
            uintptr_t raw = (uintptr_t)state->owned;
            pixels = (uint8_t *)((raw + LV_DRAW_BUF_ALIGN - 1) & ~(uintptr_t)(LV_DRAW_BUF_ALIGN - 1));
            rows = (uint32_t)h;
        }
    }

    if(pixels == NULL) {
        rows = 0;
        w = 0;
    }

    if(pixels == state->pixels && state->width == (uint16_t)w && state->rows == (uint16_t)rows) {
        return;     /* a style change that did not move the content edges */
    }

    state->pixels = pixels;
    state->width = (uint16_t)w;
    state->rows = (uint16_t)rows;

    lv_memzero(&state->image, sizeof(state->image));
    if(pixels != NULL) {
        state->image.header.magic = LV_IMAGE_HEADER_MAGIC;
        state->image.header.cf = LV_COLOR_FORMAT_I8;
        state->image.header.w = state->width;
        state->image.header.h = state->rows;
        state->image.header.stride = state->width;
        state->image.data_size = WATERFALL_PALETTE_BYTES + (uint32_t)state->width * state->rows;
        state->image.data = pixels;
        lv_memcpy(pixels, state->palette, WATERFALL_PALETTE_BYTES);
    }
    erase(state);
    refresh(obj);
}

static void release_storage(waterfall_state_t * state)
{
    if(state->owned != NULL) {
        lv_image_cache_drop(&state->image);
        lv_free(state->owned);
        state->owned = NULL;
    }
    state->pixels = NULL;
    state->width = 0;
    state->rows = 0;
    lv_memzero(&state->image, sizeof(state->image));
}

static uint8_t * indices(const waterfall_state_t * state)
{
    return state->pixels + WATERFALL_PALETTE_BYTES;
}

static void erase(waterfall_state_t * state)
{
    state->has_history = false;
    if(state->pixels != NULL) {
        lv_memzero(indices(state), (size_t)state->width * state->rows);
    }
}

/* Keep existing rows aligned in frequency with an incoming row */
static void align_history(waterfall_state_t * state, double start_hz, uint32_t span_hz)
{
    if(!state->has_history || span_hz != state->span_hz) {
        erase(state);
        state->has_history = true;
        state->span_hz = span_hz;
        state->start_hz = start_hz;
        return;
    }

    double hz_per_pixel = (double)span_hz / (double)state->width;
    long shift = lround((start_hz - state->start_hz) / hz_per_pixel);
    if(shift == 0) return;

    if(shift >= (long)state->width || shift <= -(long)state->width) {
        erase(state);
        state->has_history = true;
        state->span_hz = span_hz;
        state->start_hz = start_hz;
        return;
    }
    shift_columns(state, (int32_t)shift);
    /* Anchor to whole pixels so repeated small retunes don't accumulate drift */
    state->start_hz += (double)shift * hz_per_pixel;
}

/* Positive shift moves content left (tuned up in frequency) */
static void shift_columns(waterfall_state_t * state, int32_t shift)
{
    uint32_t magnitude = (uint32_t)(shift < 0 ? -shift : shift);
    uint32_t keep = state->width - magnitude;
    uint8_t * row = indices(state);

    for(uint32_t r = 0; r < state->rows; r++, row += state->width) {
        if(shift > 0) {
            memmove(row, row + magnitude, keep);
            lv_memzero(row + keep, magnitude);
        }
        else {
            memmove(row + magnitude, row, keep);
            lv_memzero(row, magnitude);
        }
    }
}

/* Each pixel takes the peak of the bins it covers so narrow signals survive
 * when there are more bins than pixels */
static void render_row(const waterfall_state_t * state, const uint8_t * bins, uint32_t count,
                       double start_hz, uint32_t span_hz, uint8_t * row)
{
    /* Sub-pixel offset of this row relative to the aligned history */
    double bins_per_hz = (double)count / (double)span_hz;
    double bin_offset = (state->start_hz - start_hz) * bins_per_hz;
    double bins_per_pixel = (double)count / (double)state->width;

    for(uint32_t x = 0; x < state->width; x++) {
        long first = (long)floor(bin_offset + (double)x * bins_per_pixel);
        long last = (long)floor(bin_offset + (double)(x + 1) * bins_per_pixel);
        if(last <= first) last = first + 1;
        if(last <= 0 || first >= (long)count) {
            row[x] = 0;
            continue;
        }
        if(first < 0) first = 0;
        if(last > (long)count) last = (long)count;

        uint8_t peak = bins[first];
        for(long bin = first + 1; bin < last; bin++) {
            if(bins[bin] > peak) peak = bins[bin];
        }
        row[x] = peak;
    }
}

static void refresh(lv_obj_t * obj)
{
    waterfall_state_t * state = get_state(obj);
    /* No-op unless the application has enabled LVGL's image cache, in which
     * case a cached copy of the old pixels must not be drawn */
    if(state->pixels != NULL) lv_image_cache_drop(&state->image);
    lv_obj_invalidate(obj);
}

static void draw(lv_obj_t * obj, lv_event_t * e)
{
    waterfall_state_t * state = get_state(obj);
    if(state->pixels == NULL || state->rows == 0) return;

    lv_area_t area;
    lv_obj_get_content_coords(obj, &area);
    area.x2 = area.x1 + state->width - 1;
    area.y2 = area.y1 + state->rows - 1;

    lv_draw_image_dsc_t dsc;
    lv_draw_image_dsc_init(&dsc);
    dsc.src = &state->image;
    lv_draw_image(lv_event_get_layer(e), &dsc, &area);
}

static void handle_click(lv_obj_t * obj)
{
    waterfall_state_t * state = get_state(obj);
    lv_indev_t * indev = lv_indev_active();
    if(indev == NULL || !state->has_history || state->width == 0) return;

    lv_point_t point;
    lv_indev_get_point(indev, &point);
    lv_area_t content;
    lv_obj_get_content_coords(obj, &content);
    int32_t x = point.x - content.x1;
    if(x < 0 || x >= state->width) return;

    /* Centre of the clicked pixel, relative to the newest row */
    double hz = state->start_hz + ((double)x + 0.5) * (double)state->span_hz / (double)state->width;
    state->clicked_hz = (int64_t)llround(hz);
    lv_obj_send_event(obj, LV_EVENT_VALUE_CHANGED, NULL);
}
