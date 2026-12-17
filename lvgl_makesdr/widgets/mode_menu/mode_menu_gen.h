/**
 * @file mode_menu_gen.h
 *
 */

#ifndef LVGL_PRO_MODE_MENU_GEN_H
#define LVGL_PRO_MODE_MENU_GEN_H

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
 * Create a mode_menu object
 * @param parent pointer to an object, it will be the parent of the new mode_menu
 * @return pointer to the created mode_menu
 */
lv_obj_t * mode_menu_create(lv_obj_t * parent);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_MODE_MENU_GEN_H*/