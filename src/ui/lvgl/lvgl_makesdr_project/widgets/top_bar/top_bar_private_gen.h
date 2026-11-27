/**
 * @file top_bar_private_gen.h
 *
 */

#ifndef LVGL_PRO_TOP_BAR_PRIVATE_GEN_H
#define LVGL_PRO_TOP_BAR_PRIVATE_GEN_H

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
#include "top_bar.h"

/*********************
 *      DEFINES
 *********************/

#ifndef TOP_BAR_USER_DATA
#define TOP_BAR_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * top_bar;
    lv_obj_t * row_0;
    lv_obj_t * container_0;
    lv_obj_t * vfo;
    lv_obj_t * centre_frequency;
    TOP_BAR_USER_DATA
} top_bar_t;

extern const lv_obj_class_t top_bar_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void top_bar_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_TOP_BAR_PRIVATE_GEN_H*/