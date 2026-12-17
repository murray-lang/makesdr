/**
 * @file band_menu.h
 *
 */

#ifndef LVGL_PRO_BAND_MENU_H
#define LVGL_PRO_BAND_MENU_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "band_menu_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef struct band_menu_item {
  const char * name;    /* band: value written to subject_band; category: id */
  const char * label;   /* shown text */
  const struct band_menu_item * children;  /* NULL => band (leaf), else category */
  uint16_t child_count;
} band_menu_item_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

extern void band_menu_set_items(lv_obj_t * obj, const band_menu_item_t * items, uint16_t count);

/* Extra fields appended to the generated band_menu_t (see band_menu.c). */
#define BAND_MENU_USER_DATA                                                          \
    band_menu_item_t * items;   /* deep copy owned by the widget; NULL = not set yet */ \
    uint16_t item_count;                                                             \
    int32_t open_category;      /* index into items of the open category; -1 = top level */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_BAND_MENU_H*/