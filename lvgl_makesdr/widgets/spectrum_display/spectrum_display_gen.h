/**
 * @file spectrum_display_gen.h
 *
 */

#ifndef LVGL_PRO_SPECTRUM_DISPLAY_GEN_H
#define LVGL_PRO_SPECTRUM_DISPLAY_GEN_H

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

#include "../../lvgl_makesdr_gen.h"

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
 * Create a spectrum_display object
 * @param parent pointer to an object, it will be the parent of the new spectrum_display
 * @return pointer to the created spectrum_display
 */
lv_obj_t * spectrum_display_create(lv_obj_t * parent);
/**
 * spectrum_display frequency
 * @param spectrum_display   pointer to a spectrum_display
 * @param frequency  frequency
 */
void spectrum_display_frequency(lv_obj_t * spectrum_display, lv_subject_t * frequency);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPECTRUM_DISPLAY_GEN_H*/