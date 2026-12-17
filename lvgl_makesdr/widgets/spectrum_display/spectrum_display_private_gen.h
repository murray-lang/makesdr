/**
 * @file spectrum_display_private_gen.h
 *
 */

#ifndef LVGL_PRO_SPECTRUM_DISPLAY_PRIVATE_GEN_H
#define LVGL_PRO_SPECTRUM_DISPLAY_PRIVATE_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl_private.h"
#else
    #include "lvgl_private/lvgl_private.h"
#endif
#include "spectrum_display.h"

/*********************
 *      DEFINES
 *********************/

#ifndef SPECTRUM_DISPLAY_USER_DATA
#define SPECTRUM_DISPLAY_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_subject_t * frequency;
    lv_obj_t * spectrum_panadapter;
    lv_obj_t * spectrum_waterfall;
    SPECTRUM_DISPLAY_USER_DATA
} spectrum_display_t;

extern const lv_obj_class_t spectrum_display_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void spectrum_display_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_SPECTRUM_DISPLAY_PRIVATE_GEN_H*/