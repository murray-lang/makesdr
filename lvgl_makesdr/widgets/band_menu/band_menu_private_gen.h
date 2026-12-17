/**
 * @file band_menu_private_gen.h
 *
 */

#ifndef LVGL_PRO_BAND_MENU_PRIVATE_GEN_H
#define LVGL_PRO_BAND_MENU_PRIVATE_GEN_H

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
#include "band_menu.h"

/*********************
 *      DEFINES
 *********************/

#ifndef BAND_MENU_USER_DATA
#define BAND_MENU_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * band_list;
    BAND_MENU_USER_DATA
} band_menu_t;

extern const lv_obj_class_t band_menu_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void band_menu_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BAND_MENU_PRIVATE_GEN_H*/