/*******************************************************************************
 * Size: 12 px
 * Bpp: 4
 * Opts: --font /fonts/RobotoMono-VariableFont_wght.ttf -o /fonts/roboto_mono_smaller_data.c --size 12 --bpp 4 --format lvgl --no-compress --range 0x20,0x2b,0x2d,0x2e,0x30-0x3a
 ******************************************************************************/

#ifdef __has_include
    #if __has_include("lvgl.h")
        #ifndef LV_LVGL_H_INCLUDE_SIMPLE
            #define LV_LVGL_H_INCLUDE_SIMPLE
        #endif
    #endif
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#ifndef ROBOTO_MONO_SMALLER_DATA
#define ROBOTO_MONO_SMALLER_DATA 1
#endif

#if ROBOTO_MONO_SMALLER_DATA



/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */

    /* U+002B "+" */
    0x00, 0x0b, 0x10, 0x00, 0x00, 0xe2, 0x00, 0x00,
    0x0e, 0x20, 0x04, 0xff, 0xff, 0xf8, 0x02, 0x2e,
    0x42, 0x10, 0x00, 0xe2, 0x00, 0x00, 0x0e, 0x20,
    0x00,

    /* U+002D "-" */
    0xbf, 0xff, 0xb0,

    /* U+002E "." */
    0x0a, 0x40, 0xd6,

    /* U+0030 "0" */
    0x01, 0xbf, 0xc3, 0x00, 0xb7, 0x04, 0xe0, 0x0f,
    0x00, 0x0d, 0x32, 0xf0, 0x0a, 0xf5, 0x2e, 0x2d,
    0x5b, 0x52, 0xfd, 0x20, 0xb5, 0x0f, 0x10, 0x0c,
    0x30, 0xb7, 0x04, 0xe0, 0x01, 0xbe, 0xd3, 0x00,

    /* U+0031 "1" */
    0x00, 0x01, 0x16, 0xd8, 0xba, 0xb8, 0x00, 0x88,
    0x00, 0x88, 0x00, 0x88, 0x00, 0x88, 0x00, 0x88,
    0x00, 0x88, 0x00, 0x88,

    /* U+0032 "2" */
    0x05, 0xde, 0xb1, 0x02, 0xe2, 0x0a, 0xa0, 0x57,
    0x00, 0x4d, 0x00, 0x00, 0x08, 0x90, 0x00, 0x03,
    0xe1, 0x00, 0x01, 0xe4, 0x00, 0x01, 0xd5, 0x00,
    0x00, 0xb7, 0x00, 0x00, 0x5f, 0xff, 0xff, 0x30,

    /* U+0033 "3" */
    0x05, 0xdf, 0xb1, 0x2e, 0x20, 0x99, 0x25, 0x00,
    0x4c, 0x00, 0x00, 0xa8, 0x00, 0xaf, 0xd1, 0x00,
    0x00, 0x8b, 0x24, 0x00, 0x2e, 0x3e, 0x20, 0x8b,
    0x06, 0xef, 0xb1,

    /* U+0034 "4" */
    0x00, 0x01, 0xf6, 0x00, 0x00, 0xaf, 0x60, 0x00,
    0x4c, 0xa6, 0x00, 0x0d, 0x3a, 0x60, 0x07, 0x80,
    0xa6, 0x02, 0xd0, 0x0a, 0x60, 0x8f, 0xff, 0xff,
    0x90, 0x00, 0x0a, 0x60, 0x00, 0x00, 0xa6, 0x00,

    /* U+0035 "5" */
    0x3f, 0xff, 0xf3, 0x5b, 0x22, 0x20, 0x69, 0x00,
    0x00, 0x8d, 0xdd, 0x50, 0x47, 0x26, 0xf2, 0x00,
    0x00, 0xb6, 0x61, 0x00, 0xa6, 0x99, 0x02, 0xf2,
    0x1a, 0xfd, 0x60,

    /* U+0036 "6" */
    0x00, 0x3c, 0xf0, 0x00, 0x4e, 0x62, 0x00, 0x0c,
    0x50, 0x00, 0x00, 0xf9, 0xed, 0x30, 0x1f, 0x70,
    0x6e, 0x02, 0xf0, 0x00, 0xe2, 0x0f, 0x00, 0x0e,
    0x20, 0xa9, 0x06, 0xd0, 0x01, 0xbf, 0xc2, 0x00,

    /* U+0037 "7" */
    0x5f, 0xff, 0xff, 0x60, 0x00, 0x00, 0xe1, 0x00,
    0x00, 0x5a, 0x00, 0x00, 0x0c, 0x30, 0x00, 0x04,
    0xc0, 0x00, 0x00, 0xb5, 0x00, 0x00, 0x2e, 0x00,
    0x00, 0x09, 0x80, 0x00, 0x01, 0xf1, 0x00, 0x00,

    /* U+0038 "8" */
    0x0a, 0xed, 0x50, 0x8a, 0x03, 0xf1, 0xb5, 0x00,
    0xd3, 0x7b, 0x04, 0xe0, 0x0d, 0xff, 0x60, 0xa9,
    0x03, 0xe2, 0xe2, 0x00, 0xa6, 0xb8, 0x02, 0xe3,
    0x2b, 0xfe, 0x60,

    /* U+0039 "9" */
    0x02, 0xbf, 0xb2, 0x00, 0xc7, 0x08, 0xb0, 0x0f,
    0x00, 0x0f, 0x11, 0xf0, 0x00, 0xd3, 0x0c, 0x80,
    0x6f, 0x20, 0x2c, 0xf9, 0xe1, 0x00, 0x00, 0x2d,
    0x00, 0x01, 0x4d, 0x60, 0x00, 0xed, 0x60, 0x00,

    /* U+003A ":" */
    0x9b, 0x68, 0x00, 0x00, 0x00, 0x78, 0x9b
};

/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 115, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 0, .adv_w = 115, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 25, .adv_w = 115, .box_w = 5, .box_h = 1, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 28, .adv_w = 115, .box_w = 3, .box_h = 2, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 31, .adv_w = 115, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 63, .adv_w = 115, .box_w = 4, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 83, .adv_w = 115, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 115, .adv_w = 115, .box_w = 6, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 142, .adv_w = 115, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 174, .adv_w = 115, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 201, .adv_w = 115, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 233, .adv_w = 115, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 265, .adv_w = 115, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 292, .adv_w = 115, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 324, .adv_w = 115, .box_w = 2, .box_h = 7, .ofs_x = 3, .ofs_y = 0}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/

static const uint16_t unicode_list_0[] = {
    0x00, 0x0b, 0x0d, 0x0e
};

/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 15, .glyph_id_start = 1,
        .unicode_list = unicode_list_0, .glyph_id_ofs_list = NULL, .list_length = 4, .type = LV_FONT_FMT_TXT_CMAP_SPARSE_TINY
    },
    {
        .range_start = 48, .range_length = 11, .glyph_id_start = 5,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 2,
    .bpp = 4,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif

};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t roboto_mono_smaller_data = {
#else
lv_font_t roboto_mono_smaller_data = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 10,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if LV_VERSION_CHECK(9, 6, 0) || LVGL_VERSION_MAJOR >= 10
    .cap_height = 9,           /*Cap height of the font*/
    .x_height = 6,               /*x-height of the font*/
#endif
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 1,
#endif

#if LV_VERSION_CHECK(9, 3, 0) || LVGL_VERSION_MAJOR >= 10
    .static_bitmap = 1,    /*Bitmaps are stored as const so they are always static if not compressed */
#endif

    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if ROBOTO_MONO_SMALLER_DATA*/
