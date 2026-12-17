/**
 * @file mode_menu.h
 *
 */

#ifndef LVGL_PRO_MODE_MENU_H
#define LVGL_PRO_MODE_MENU_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "mode_menu_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef struct mode_menu_item {
  const char * name;    /* value written to subject_mode */
  const char * label;   /* shown text; NULL => name */
} mode_menu_item_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

/* Replaces the menu's rows. items are copied, so needn't outlive the call. */
extern void mode_menu_set_items(lv_obj_t * obj, const mode_menu_item_t * items, uint16_t count);

/* Extra fields appended to the generated mode_menu_t (see mode_menu.c). */
#define MODE_MENU_USER_DATA                                                          \
    mode_menu_item_t * items;   /* deep copy owned by the widget; NULL = not set yet */ \
    uint16_t item_count;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_MODE_MENU_H*/