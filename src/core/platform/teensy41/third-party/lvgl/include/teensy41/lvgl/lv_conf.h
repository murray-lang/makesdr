/*
 * LVGL's configuration for the Teensy 4.1 with an ILI9341. Only what differs from the defaults,
 * which are in LVGL's lv_conf_internal.h. lv_conf_template.h explains every option.
 */
#ifndef LV_CONF_H
#define LV_CONF_H

/* As the display takes it: no conversion */
#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_RGB565

/* LVGL's own heap, in OCRAM (the section is board.h's BOARD_OCRAM_BSS). Nothing else in LVGL
   uses this attribute. */
#define LV_USE_STDLIB_MALLOC LV_STDLIB_BUILTIN
#ifndef LV_MEM_SIZE                /* an app may need more: define it for the whole build */
#define LV_MEM_SIZE (64 * 1024U)
#endif
#define LV_ATTRIBUTE_LARGE_RAM_ARRAY __attribute__((section(".bss.ocram")))

/* All of LVGL runs in one task. The transfer to the display doesn't need the CPU, so there is
   nothing to gain from a drawing thread. */
#define LV_USE_OS LV_OS_NONE

#define LV_DEF_REFR_PERIOD 33      /* ms */
#define LV_DPI_DEF 143             /* 320x240 on 2.8" */

/* To the console */
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

#define LV_FONT_MONTSERRAT_14 1

/* lvgl_makesdr needs these */
#define LV_USE_THEME_SIMPLE 1
#define LV_USE_TRANSLATION 1
#define LV_USE_OBJ_NAME 1

#define LV_USE_GENERIC_MIPI 1
#define LV_USE_ILI9341 1

#endif /* LV_CONF_H */
