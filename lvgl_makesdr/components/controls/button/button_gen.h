/**
 * @file button_gen.h
 */

#ifndef LVGL_PRO_BUTTON_GEN_H
#define LVGL_PRO_BUTTON_GEN_H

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

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * button_create(lv_obj_t * parent, const char * text, const void * icon, lv_color_t bg_color, lv_color_t text_color, int32_t radius);
/**
 * Set the `text` property of a button, and notify everything bound to it.
 * @param obj       pointer to a button, or to any widget inside one
 * @param text  the new value. It is copied, so it need not stay alive
 */
void button_set_text(lv_obj_t * obj, const char * text);

/**
 * Get the current `text` property of a button.
 * @param obj       pointer to a button, or to any widget inside one
 * @return          the current value, or NULL if `obj` is not in a button
 */
const char * button_get_text(lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BUTTON_GEN_H*/