/**
 * @file bottom_bar_gen.h
 *
 */

#ifndef LVGL_PRO_BOTTOM_BAR_GEN_H
#define LVGL_PRO_BOTTOM_BAR_GEN_H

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
 * Create a bottom_bar object
 * @param parent pointer to an object, it will be the parent of the new bottom_bar
 * @return pointer to the created bottom_bar
 */
lv_obj_t * bottom_bar_create(lv_obj_t * parent);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BOTTOM_BAR_GEN_H*/