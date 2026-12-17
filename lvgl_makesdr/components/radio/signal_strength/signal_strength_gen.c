/**
 * @file signal_strength_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "signal_strength_gen.h"
#include "../../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * signal_strength_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_base;
    static lv_style_t s_main;
    static lv_style_t s_items;
    static lv_style_t s_indicator;
    static lv_style_t db_main;
    static lv_style_t db_items;
    static lv_style_t db_indicator;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_base);
        lv_style_init(&s_main);
        lv_style_init(&s_items);
        lv_style_init(&s_indicator);
        lv_style_init(&db_main);
        lv_style_init(&db_items);
        lv_style_init(&db_indicator);

        lv_style_set_bg_opa(&style_base, (255 * 100 / 100));
        lv_style_set_bg_color(&style_base, lv_color_hex(0x061922));
        lv_style_set_line_color(&s_main, lv_color_hex(0xd1d5db));
        lv_style_set_line_width(&s_main, 1);
        lv_style_set_length(&s_items, 6);
        lv_style_set_line_color(&s_items, lv_color_hex(0x9ca3af));
        lv_style_set_line_width(&s_items, 1);
        lv_style_set_length(&s_indicator, 6);
        lv_style_set_line_color(&s_indicator, lv_color_hex(0xffffff));
        lv_style_set_line_width(&s_indicator, 1);
        lv_style_set_text_color(&s_indicator, lv_color_hex(0xffffff));
        lv_style_set_text_font(&s_indicator, roboto_mono_tiny);
        lv_style_set_line_color(&db_main, lv_color_hex(0xef4444));
        lv_style_set_line_width(&db_main, 1);
        lv_style_set_length(&db_items, 6);
        lv_style_set_line_color(&db_items, lv_color_hex(0xef4444));
        lv_style_set_line_width(&db_items, 1);
        lv_style_set_length(&db_indicator, 6);
        lv_style_set_line_color(&db_indicator, lv_color_hex(0xef4444));
        lv_style_set_line_width(&db_indicator, 1);
        lv_style_set_text_color(&db_indicator, lv_color_hex(0xef4444));
        lv_style_set_text_font(&db_indicator, roboto_mono_tiny);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LVGL_MAKESDR_CHECK_COMPILE_TARGET(LVGL_MAKESDR_TARGET_ALL)
    if (lvgl_makesdr_check_target(LVGL_MAKESDR_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "signal_strength_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 30);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);

        lv_obj_add_style(lv_obj_0, &style_screen_dark, 0);
        lv_obj_set_style_enabled(lv_obj_0, &style_screen_dark, 0, true);
        lv_obj_t * main_column = column_create(lv_obj_0, 0, 0, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
        lv_obj_set_name(main_column, "main_column");
        lv_obj_set_width(main_column, lv_pct(100));
        lv_obj_set_height(main_column, lv_pct(100));
        lv_obj_t * row_0 = row_create(main_column, 0, 0, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_0, lv_pct(100));
        lv_obj_set_height(row_0, lv_pct(30));
        lv_obj_set_style_pad_left(row_0, 5, 0);
        lv_obj_set_style_pad_right(row_0, 11, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(row_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_all(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_t * s0_to_s9 = lv_bar_create(lv_obj_1);
        lv_obj_set_name(s0_to_s9, "s0_to_s9");
        lv_obj_set_flex_grow(s0_to_s9, 54);
        lv_obj_set_height(s0_to_s9, lv_pct(100));
        lv_bar_set_min_value(s0_to_s9, -114);
        lv_bar_set_max_value(s0_to_s9, -60);
        lv_bar_bind_value(s0_to_s9, subject_rssi);
        lv_obj_set_style_radius(s0_to_s9, 0, LV_PART_MAIN);
        lv_obj_set_style_radius(s0_to_s9, 0, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(s0_to_s9, lv_color_hex(0x1f2937), LV_PART_MAIN);
        lv_obj_set_style_bg_color(s0_to_s9, lv_color_hex(0x22c55e), LV_PART_INDICATOR);

        lv_obj_t * twenty_over = lv_bar_create(lv_obj_1);
        lv_obj_set_name(twenty_over, "twenty_over");
        lv_obj_set_flex_grow(twenty_over, 20);
        lv_obj_set_height(twenty_over, lv_pct(100));
        lv_bar_set_min_value(twenty_over, -59);
        lv_bar_set_max_value(twenty_over, -40);
        lv_bar_bind_value(twenty_over, subject_rssi);
        lv_obj_set_style_radius(twenty_over, 0, LV_PART_MAIN);
        lv_obj_set_style_radius(twenty_over, 0, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(twenty_over, lv_color_hex(0x1f2937), LV_PART_MAIN);
        lv_obj_set_style_bg_color(twenty_over, lv_color_hex(0xeab308), LV_PART_INDICATOR);

        lv_obj_t * forty_over = lv_bar_create(lv_obj_1);
        lv_obj_set_name(forty_over, "forty_over");
        lv_obj_set_flex_grow(forty_over, 20);
        lv_obj_set_height(forty_over, lv_pct(100));
        lv_bar_set_min_value(forty_over, -39);
        lv_bar_set_max_value(forty_over, -20);
        lv_bar_bind_value(forty_over, subject_rssi);
        lv_obj_set_style_radius(forty_over, 0, LV_PART_MAIN);
        lv_obj_set_style_radius(forty_over, 0, LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(forty_over, lv_color_hex(0x1f2937), LV_PART_MAIN);
        lv_obj_set_style_bg_color(forty_over, lv_color_hex(0xef4444), LV_PART_INDICATOR);

        lv_obj_t * row_1 = row_create(main_column, 0, 0, 0, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
        lv_obj_set_width(row_1, lv_pct(100));
        lv_obj_set_height(row_1, lv_pct(60));
        lv_obj_set_style_pad_left(row_1, 5, 0);
        lv_obj_set_style_pad_right(row_1, 11, 0);
        lv_obj_t * lv_scale_0 = lv_scale_create(row_1);
        lv_obj_set_height(lv_scale_0, lv_pct(70));
        lv_obj_set_flex_grow(lv_scale_0, 54);
        lv_scale_set_mode(lv_scale_0, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
        lv_scale_set_min_value(lv_scale_0, 1);
        lv_scale_set_max_value(lv_scale_0, 9);
        lv_scale_set_total_tick_count(lv_scale_0, 9);
        lv_scale_set_major_tick_every(lv_scale_0, 2);
        lv_scale_set_label_show(lv_scale_0, true);
        static const char *lv_scale_0_text_src_0[] = {"1", "3", "5", "7", "9", NULL};
        lv_scale_set_text_src(lv_scale_0, lv_scale_0_text_src_0);
        lv_obj_add_style(lv_scale_0, &s_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_scale_0, &s_items, LV_PART_ITEMS);
        lv_obj_add_style(lv_scale_0, &s_main, LV_PART_MAIN);

        lv_obj_t * lv_scale_1 = lv_scale_create(row_1);
        lv_obj_set_height(lv_scale_1, lv_pct(70));
        lv_obj_set_flex_grow(lv_scale_1, 40);
        lv_scale_set_mode(lv_scale_1, LV_SCALE_MODE_HORIZONTAL_BOTTOM);
        lv_scale_set_min_value(lv_scale_1, 0);
        lv_scale_set_max_value(lv_scale_1, 40);
        lv_scale_set_total_tick_count(lv_scale_1, 5);
        lv_scale_set_major_tick_every(lv_scale_1, 1);
        lv_scale_set_label_show(lv_scale_1, true);
        static const char *lv_scale_1_text_src_0[] = {"", "10", "20", "30", "40", NULL};
        lv_scale_set_text_src(lv_scale_1, lv_scale_1_text_src_0);
        lv_obj_add_style(lv_scale_1, &db_indicator, LV_PART_INDICATOR);
        lv_obj_add_style(lv_scale_1, &db_items, LV_PART_ITEMS);
        lv_obj_add_style(lv_scale_1, &db_main, LV_PART_MAIN);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

