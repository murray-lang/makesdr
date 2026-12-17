/**
 * @file waterfall_private_gen.h
 *
 */

#ifndef LVGL_PRO_WATERFALL_PRIVATE_GEN_H
#define LVGL_PRO_WATERFALL_PRIVATE_GEN_H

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
#include "waterfall.h"

/*********************
 *      DEFINES
 *********************/

#ifndef WATERFALL_USER_DATA
#define WATERFALL_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    WATERFALL_USER_DATA
} waterfall_t;

extern const lv_obj_class_t waterfall_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void waterfall_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_WATERFALL_PRIVATE_GEN_H*/