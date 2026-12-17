/**
 * @file frequency_display_gen.h
 */

#ifndef LVGL_PRO_FREQUENCY_DISPLAY_GEN_H
#define LVGL_PRO_FREQUENCY_DISPLAY_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef enum {
    FREQUENCY_DISPLAY_SIZE_LARGE = 0,
    FREQUENCY_DISPLAY_SIZE_MEDIUM = 1,
    FREQUENCY_DISPLAY_SIZE_SMALL = 2,
    FREQUENCY_DISPLAY_SIZE_TINY = 3
} frequency_display_size_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * frequency_display_create(lv_obj_t * parent, int32_t frequency, bool show_hz);
/**
 * Set the `size` variant of a frequency_display.
 * @param obj       pointer to a frequency_display, or to any widget inside one
 * @param size  the option to switch to
 */
void frequency_display_set_size(lv_obj_t * obj, frequency_display_size_t size);

/**
 * Get the current `size` variant of a frequency_display.
 * @param obj       pointer to a frequency_display, or to any widget inside one
 * @return          the current option, or the first one if `obj` is not in a frequency_display
 */
frequency_display_size_t frequency_display_get_size(lv_obj_t * obj);

/**
 * Set the `frequency` property of a frequency_display, and notify everything bound to it.
 * @param obj       pointer to a frequency_display, or to any widget inside one
 * @param frequency  the new value
 */
void frequency_display_set_frequency(lv_obj_t * obj, int32_t frequency);

/**
 * Get the current `frequency` property of a frequency_display.
 * @param obj       pointer to a frequency_display, or to any widget inside one
 * @return          the current value, or 0 if `obj` is not in a frequency_display
 */
int32_t frequency_display_get_frequency(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_FREQUENCY_DISPLAY_GEN_H*/