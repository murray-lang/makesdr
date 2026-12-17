/**
 * @file mode_menu_private_gen.h
 *
 */

#ifndef LVGL_PRO_MODE_MENU_PRIVATE_GEN_H
#define LVGL_PRO_MODE_MENU_PRIVATE_GEN_H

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
#include "mode_menu.h"

/*********************
 *      DEFINES
 *********************/

#ifndef MODE_MENU_USER_DATA
#define MODE_MENU_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * mode_list;
    MODE_MENU_USER_DATA
} mode_menu_t;

extern const lv_obj_class_t mode_menu_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if defined(LV_USE_XML) && LV_USE_XML
    void mode_menu_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_MODE_MENU_PRIVATE_GEN_H*/