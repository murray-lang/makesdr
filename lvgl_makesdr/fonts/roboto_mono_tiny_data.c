/*******************************************************************************
 * Size: 9 px
 * Bpp: 4
 * Opts: --font /fonts/RobotoMono-VariableFont_wght.ttf -o /fonts/roboto_mono_tiny_data.c --size 9 --bpp 4 --format lvgl --no-compress --range 0x20,0x2b,0x2d,0x2e,0x30-0x3a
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

#ifndef ROBOTO_MONO_TINY_DATA
#define ROBOTO_MONO_TINY_DATA 1
#endif

#if ROBOTO_MONO_TINY_DATA



/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */

    /* U+002B "+" */
    0x00, 0x81, 0x00, 0x0a, 0x10, 0x6d, 0xfd, 0xc0,
    0x0a, 0x10, 0x00, 0xa1, 0x00,

    /* U+002D "-" */
    0x0a, 0xaa, 0x30,

    /* U+002E "." */
    0x20, 0xa5,

    /* U+0030 "0" */
    0x08, 0xbb, 0x12, 0xa0, 0x39, 0x57, 0x08, 0xb5,
    0x8a, 0x5c, 0x5d, 0x20, 0xc2, 0xa0, 0x39, 0x08,
    0xbb, 0x10,

    /* U+0031 "1" */
    0x00, 0x43, 0x0c, 0xc6, 0x00, 0x66, 0x00, 0x66,
    0x00, 0x66, 0x00, 0x66, 0x00, 0x66,

    /* U+0032 "2" */
    0x1a, 0xba, 0x07, 0x50, 0x84, 0x10, 0x08, 0x40,
    0x02, 0xb0, 0x01, 0xc1, 0x00, 0xb3, 0x00, 0x6e,
    0xaa, 0x70,

    /* U+0033 "3" */
    0x0b, 0xba, 0x06, 0x50, 0x84, 0x00, 0x09, 0x30,
    0x2b, 0xc0, 0x00, 0x08, 0x56, 0x40, 0x76, 0x1b,
    0xba, 0x00,

    /* U+0034 "4" */
    0x00, 0x1f, 0x00, 0x09, 0xe0, 0x02, 0x9b, 0x00,
    0xa2, 0xb0, 0x39, 0x0b, 0x08, 0xba, 0xea, 0x00,
    0x0b, 0x00,

    /* U+0035 "5" */
    0x0a, 0xdd, 0x80, 0xc0, 0x00, 0x0d, 0xbb, 0x20,
    0x30, 0x4a, 0x00, 0x00, 0xc0, 0xb0, 0x2a, 0x06,
    0xbb, 0x20,

    /* U+0036 "6" */
    0x02, 0xb9, 0x00, 0xc1, 0x00, 0x3c, 0xba, 0x05,
    0xa0, 0x67, 0x57, 0x02, 0x92, 0xb0, 0x57, 0x07,
    0xbb, 0x10,

    /* U+0037 "7" */
    0x5b, 0xbc, 0xc0, 0x00, 0x56, 0x00, 0x0b, 0x00,
    0x03, 0x90, 0x00, 0xa2, 0x00, 0x1b, 0x00, 0x07,
    0x50, 0x00,

    /* U+0038 "8" */
    0x06, 0xbb, 0x20, 0xd0, 0x39, 0x0d, 0x04, 0x80,
    0x7d, 0xe2, 0x1b, 0x02, 0xb2, 0xb0, 0x1c, 0x08,
    0xbb, 0x30,

    /* U+0039 "9" */
    0x08, 0xba, 0x02, 0xa0, 0x66, 0x57, 0x02, 0xa2,
    0xb0, 0x6a, 0x07, 0xba, 0x80, 0x00, 0x93, 0x05,
    0xb6, 0x00,

    /* U+003A ":" */
    0x78, 0x11, 0x00, 0x11, 0x78
};

/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 86, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 0, .adv_w = 86, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 13, .adv_w = 86, .box_w = 5, .box_h = 1, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 16, .adv_w = 86, .box_w = 2, .box_h = 2, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 18, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 36, .adv_w = 86, .box_w = 4, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 50, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 68, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 86, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 104, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 122, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 140, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 158, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 176, .adv_w = 86, .box_w = 5, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 194, .adv_w = 86, .box_w = 2, .box_h = 5, .ofs_x = 2, .ofs_y = 0}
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
const lv_font_t roboto_mono_tiny_data = {
#else
lv_font_t roboto_mono_tiny_data = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 7,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if LV_VERSION_CHECK(9, 6, 0) || LVGL_VERSION_MAJOR >= 10
    .cap_height = 6,           /*Cap height of the font*/
    .x_height = 5,               /*x-height of the font*/
#endif
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -1,
    .underline_thickness = 0,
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



#endif /*#if ROBOTO_MONO_TINY_DATA*/
