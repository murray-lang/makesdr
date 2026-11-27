/**
 * @file bottom_bar_private_gen.h
 *
 */

#ifndef LVGL_PRO_BOTTOM_BAR_PRIVATE_GEN_H
#define LVGL_PRO_BOTTOM_BAR_PRIVATE_GEN_H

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
#include "bottom_bar.h"

/*********************
 *      DEFINES
 *********************/

#ifndef BOTTOM_BAR_USER_DATA
#define BOTTOM_BAR_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * bottom_bar;
    lv_obj_t * row_0;
    lv_obj_t * settings_button;
    lv_obj_t * band_button;
    lv_obj_t * container_0;
    lv_obj_t * agc_button;
    lv_obj_t * mode_button;
    lv_obj_t * volume_button;
    BOTTOM_BAR_USER_DATA
} bottom_bar_t;

extern const lv_obj_class_t bottom_bar_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void bottom_bar_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BOTTOM_BAR_PRIVATE_GEN_H*/