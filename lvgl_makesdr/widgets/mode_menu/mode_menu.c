/**
 * @file mode_menu.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "mode_menu_private_gen.h"
#include "../../lvgl_makesdr.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static mode_menu_item_t * copy_items(const mode_menu_item_t * src, uint16_t count, uint16_t * out_count);
static void free_items(mode_menu_item_t * items, uint16_t count);

static void render(lv_obj_t * obj);
static void add_mode_row(lv_obj_t * list, const mode_menu_item_t * mode);

static void mode_clicked_cb(lv_event_t * e);
static void update_checked(lv_obj_t * obj);
static void subject_mode_observer_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void mode_menu_constructor_hook(lv_obj_t * obj)
{
    /* items/item_count are already zeroed by lv_obj_class_create_obj().
     * Until mode_menu_set_items() is called, the rows from the XML stay. */

    /* Keep the highlighted row in step with the current mode, however it
     * changes: this menu, the radio, an encoder...
     * The _obj variant removes the observer when the widget is deleted. */
    lv_subject_add_observer_obj(subject_mode, subject_mode_observer_cb, obj, NULL);
}

void mode_menu_destructor_hook(lv_obj_t * obj)
{
    mode_menu_t * widget = (mode_menu_t *)obj;

    free_items(widget->items, widget->item_count);
    widget->items = NULL;
    widget->item_count = 0;
}

void mode_menu_event_hook(lv_event_t * e)
{
    LV_UNUSED(e);
}

void mode_menu_set_items(lv_obj_t * obj, const mode_menu_item_t * items, uint16_t count)
{
    LV_CHECK_OBJ(obj, &mode_menu_class, return);
    mode_menu_t * widget = (mode_menu_t *)obj;

    /* Delete the rows first: their event user_data points into the old copy. */
    if (widget->mode_list) lv_obj_clean(widget->mode_list);

    free_items(widget->items, widget->item_count);
    widget->items = copy_items(items, count, &widget->item_count);

    render(obj);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Deep-copies src. Returns NULL with *out_count == 0 if nothing is left. */
static mode_menu_item_t * copy_items(const mode_menu_item_t * src, uint16_t count, uint16_t * out_count)
{
    *out_count = 0;
    if (src == NULL || count == 0) return NULL;

    mode_menu_item_t * dst = lv_malloc_zeroed(count * sizeof(mode_menu_item_t));
    if (dst == NULL) {
        LV_LOG_ERROR("mode_menu: out of memory copying %u items", (unsigned)count);
        return NULL;
    }

    uint16_t n = 0;
    for (uint16_t i = 0; i < count; i++) {
        const mode_menu_item_t * s = &src[i];
        mode_menu_item_t * d = &dst[n];

        const char * name  = s->name ? s->name : "";
        const char * label = (s->label && s->label[0] != '\0') ? s->label : name;
        d->name  = lv_strdup(name);
        d->label = lv_strdup(label);
        if (d->name == NULL || d->label == NULL) {
            LV_LOG_ERROR("mode_menu: out of memory copying '%s'", name);
            lv_free((void *)d->name);
            lv_free((void *)d->label);
            lv_memzero(d, sizeof(*d));
            continue;
        }
        n++;
    }

    if (n == 0) {
        lv_free(dst);
        return NULL;
    }
    *out_count = n;
    return dst;
}

static void free_items(mode_menu_item_t * items, uint16_t count)
{
    if (items == NULL) return;
    for (uint16_t i = 0; i < count; i++) {
        lv_free((void *)items[i].name);
        lv_free((void *)items[i].label);
    }
    lv_free(items);
}

/* Rebuilds mode_list from the stored copy. */
static void render(lv_obj_t * obj)
{
    mode_menu_t * widget = (mode_menu_t *)obj;
    lv_obj_t * list = widget->mode_list;
    if (list == NULL) return;

    lv_obj_clean(list);
    for (uint16_t i = 0; i < widget->item_count; i++) {
        add_mode_row(list, &widget->items[i]);
    }

    update_checked(obj);
}

static void add_mode_row(lv_obj_t * list, const mode_menu_item_t * mode)
{
    lv_obj_t * row = list_item_create(list, mode->label, "", NULL);
    if (row == NULL) return;

    /* Always bubble to mode_list: its CLICKED handler (mode_menu.xml) closes
     * the menu if the subject_auto_close_menus user option is on. */
    lv_obj_set_event_bubble(row, true);
    /* mode is owned by the widget's copy and outlives the row.
     * user_data identifies the row for update_checked(). */
    lv_obj_set_user_data(row, (void *)mode);
    lv_obj_add_event_cb(row, mode_clicked_cb, LV_EVENT_CLICKED, (void *)mode->name);
}

static void mode_clicked_cb(lv_event_t * e)
{
    const char * name = lv_event_get_user_data(e);
    lv_subject_set_string(subject_mode, name);
}

/* Checks the row of the current mode. */
static void update_checked(lv_obj_t * obj)
{
    mode_menu_t * widget = (mode_menu_t *)obj;
    if (widget->mode_list == NULL || widget->items == NULL) return;

    const char * current = lv_subject_get_string(subject_mode);

    /* Rows may have just been created; scroll_to_view needs their positions. */
    lv_obj_update_layout(widget->mode_list);

    const uint32_t row_count = lv_obj_get_child_count(widget->mode_list);
    for (uint32_t i = 0; i < row_count; i++) {
        lv_obj_t * row = lv_obj_get_child(widget->mode_list, (int32_t)i);
        const mode_menu_item_t * item = lv_obj_get_user_data(row);
        if (item == NULL) continue;

        const bool checked = current != NULL && lv_streq(item->name, current);
        lv_obj_set_checked(row, checked);
        if (checked) lv_obj_scroll_to_view(row, LV_ANIM_OFF);
    }
}

static void subject_mode_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    mode_menu_t * widget = (mode_menu_t *)obj;
    if (widget->items == NULL) return;   /* still showing the XML placeholder rows */

    update_checked(obj);
}
