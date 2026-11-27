/**
 * @file frequency_display_large_gen.h
 *
 */

#ifndef LVGL_PRO_FREQUENCY_DISPLAY_LARGE_GEN_H
#define LVGL_PRO_FREQUENCY_DISPLAY_LARGE_GEN_H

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

#include "../../lvgl_makesdr_project_gen.h"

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
 * Create a frequency_display_large object
 * @param parent pointer to an object, it will be the parent of the new frequency_display_large
 * @return pointer to the created frequency_display_large
 */
lv_obj_t * frequency_display_large_create(lv_obj_t * parent);
/**
 * Radio frequency in Hz.
 * @param frequency_display_large   pointer to a frequency_display_large
 * @param frequency  Radio frequency in Hz.
 */
void frequency_display_large_set_frequency(lv_obj_t * frequency_display_large, int32_t frequency);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_FREQUENCY_DISPLAY_LARGE_GEN_H*/