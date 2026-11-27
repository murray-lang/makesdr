/**
 * @file frequency_display_small.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "frequency_display_small_private_gen.h"
#include "../../lvgl_makesdr_project.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void frequency_display_small_constructor_hook(lv_obj_t * obj)
{

}

void frequency_display_small_destructor_hook(lv_obj_t * obj)
{

}

void frequency_display_small_event_hook(lv_event_t * e)
{

}

void frequency_display_small_set_frequency(lv_obj_t * frequency_display_small, int32_t frequency)
{
    const frequency_display_small_t * widget = (frequency_display_small_t *)frequency_display_small;

    if(frequency < 0) frequency = 0;

    int khz = frequency / 1000;
    int hz  = frequency % 1000;

    lv_obj_t* khz_obj = lv_obj_find_by_name((const lv_obj_t *)widget, "khz");
    lv_obj_t* hz_obj = lv_obj_find_by_name((const lv_obj_t *)widget, "hz");

    lv_label_set_text_fmt(khz_obj, "%" LV_PRId32, khz);
    lv_label_set_text_fmt(hz_obj, "%03" LV_PRId32, hz);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/