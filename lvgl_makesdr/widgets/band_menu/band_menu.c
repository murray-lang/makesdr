/**
 * @file band_menu.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "band_menu_private_gen.h"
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

static band_menu_item_t * copy_items(const band_menu_item_t * src, uint16_t count,
                                     bool allow_categories, uint16_t * out_count);
static void free_items(band_menu_item_t * items, uint16_t count);

static void render(lv_obj_t * obj);
static void schedule_render(lv_obj_t * obj);
static void render_async_cb(void * obj);

static void add_band_row(lv_obj_t * list, const band_menu_item_t * band);
static void add_category_row(lv_obj_t * obj, lv_obj_t * list, int32_t index);
static void add_back_row(lv_obj_t * obj, lv_obj_t * list, const band_menu_item_t * category);
static void add_symbol(lv_obj_t * row, const char * symbol, bool leading);

static void band_clicked_cb(lv_event_t * e);
static void category_clicked_cb(lv_event_t * e);
static void back_clicked_cb(lv_event_t * e);

static int32_t find_category_of(const band_menu_t * widget, const char * band_name);
static bool is_top_level_band(const band_menu_t * widget, const char * band_name);
static void update_checked(lv_obj_t * obj);
static void subject_band_observer_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void band_menu_constructor_hook(lv_obj_t * obj)
{
    band_menu_t * widget = (band_menu_t *)obj;
    /* items/item_count are already zeroed by lv_obj_class_create_obj().
     * Until band_menu_set_items() is called, the rows from the XML stay. */
    widget->open_category = -1;

    /* Keep the highlighted row (and the open category) in step with the
     * current band, however it changes: this menu, the radio, an encoder...
     * The _obj variant removes the observer when the widget is deleted. */
    lv_subject_add_observer_obj(subject_band, subject_band_observer_cb, obj, NULL);
}

void band_menu_destructor_hook(lv_obj_t * obj)
{
    band_menu_t * widget = (band_menu_t *)obj;

    lv_async_call_cancel(render_async_cb, obj);
    free_items(widget->items, widget->item_count);
    widget->items = NULL;
    widget->item_count = 0;
}

void band_menu_event_hook(lv_event_t * e)
{
    LV_UNUSED(e);
}

void band_menu_set_items(lv_obj_t * obj, const band_menu_item_t * items, uint16_t count)
{
    LV_CHECK_OBJ(obj, &band_menu_class, return);
    band_menu_t * widget = (band_menu_t *)obj;

    lv_async_call_cancel(render_async_cb, obj);

    /* Delete the rows first: their event user_data points into the old copy. */
    if (widget->band_list) lv_obj_clean(widget->band_list);

    free_items(widget->items, widget->item_count);
    widget->items = copy_items(items, count, true, &widget->item_count);
    /* Start in the category of the current band, if it is in one. */
    widget->open_category = find_category_of(widget, lv_subject_get_string(subject_band));

    render(obj);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static inline bool is_category(const band_menu_item_t * item)
{
    return item->children != NULL;
}

/* Deep-copies src, dropping entries that can't be shown: categories when
 * allow_categories is false (i.e. nested ones), and categories that end up
 * with no bands. Returns NULL with *out_count == 0 if nothing is left. */
static band_menu_item_t * copy_items(const band_menu_item_t * src, uint16_t count,
                                     bool allow_categories, uint16_t * out_count)
{
    *out_count = 0;
    if (src == NULL || count == 0) return NULL;

    band_menu_item_t * dst = lv_malloc_zeroed(count * sizeof(band_menu_item_t));
    if (dst == NULL) {
        LV_LOG_ERROR("band_menu: out of memory copying %u items", (unsigned)count);
        return NULL;
    }

    uint16_t n = 0;
    for (uint16_t i = 0; i < count; i++) {
        const band_menu_item_t * s = &src[i];
        band_menu_item_t * d = &dst[n];

        if (is_category(s)) {
            if (!allow_categories) {
                LV_LOG_WARN("band_menu: nested category '%s' ignored", s->name ? s->name : "");
                continue;
            }
            uint16_t child_count;
            d->children = copy_items(s->children, s->child_count, false, &child_count);
            if (d->children == NULL) continue;   /* empty category: nothing to open */
            d->child_count = child_count;
        }

        const char * name  = s->name ? s->name : "";
        const char * label = s->label ? s->label : name;
        d->name  = lv_strdup(name);
        d->label = lv_strdup(label);
        if (d->name == NULL || d->label == NULL) {
            LV_LOG_ERROR("band_menu: out of memory copying '%s'", name);
            lv_free((void *)d->name);
            lv_free((void *)d->label);
            free_items((band_menu_item_t *)d->children, d->child_count);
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

static void free_items(band_menu_item_t * items, uint16_t count)
{
    if (items == NULL) return;
    for (uint16_t i = 0; i < count; i++) {
        lv_free((void *)items[i].name);
        lv_free((void *)items[i].label);
        free_items((band_menu_item_t *)items[i].children, items[i].child_count);
    }
    lv_free(items);
}

/* Rebuilds band_list from the stored copy for the current level. */
static void render(lv_obj_t * obj)
{
    band_menu_t * widget = (band_menu_t *)obj;
    lv_obj_t * list = widget->band_list;
    if (list == NULL) return;

    lv_obj_clean(list);

    const int32_t open = widget->open_category;
    if (open >= 0 && open < widget->item_count && is_category(&widget->items[open])) {
        const band_menu_item_t * category = &widget->items[open];
        add_back_row(obj, list, category);
        for (uint16_t i = 0; i < category->child_count; i++) {
            add_band_row(list, &category->children[i]);
        }
    }
    else {
        widget->open_category = -1;
        for (uint16_t i = 0; i < widget->item_count; i++) {
            if (is_category(&widget->items[i])) add_category_row(obj, list, i);
            else add_band_row(list, &widget->items[i]);
        }
    }

    update_checked(obj);
}

/* Navigation is triggered from a row's own CLICKED handler, and render()
 * deletes that row, so defer the rebuild until after event processing. */
static void schedule_render(lv_obj_t * obj)
{
    lv_async_call_cancel(render_async_cb, obj);
    lv_async_call(render_async_cb, obj);
}

static void render_async_cb(void * obj)
{
    render((lv_obj_t *)obj);
}

static void add_band_row(lv_obj_t * list, const band_menu_item_t * band)
{
    lv_obj_t * row = list_item_create(list, band->label, "", NULL);
    if (row == NULL) return;

    /* Always bubble to band_list: its CLICKED handler (band_menu.xml) closes
     * the menu if the subject_auto_close_menus user option is on. */
    lv_obj_set_event_bubble(row, true);
    /* band is owned by the widget's copy and outlives the row.
     * user_data identifies the row for update_checked(). */
    lv_obj_set_user_data(row, (void *)band);
    lv_obj_add_event_cb(row, band_clicked_cb, LV_EVENT_CLICKED, (void *)band->name);
}

static void add_category_row(lv_obj_t * obj, lv_obj_t * list, int32_t index)
{
    band_menu_t * widget = (band_menu_t *)obj;
    lv_obj_t * row = list_item_create(list, widget->items[index].label, "", NULL);
    if (row == NULL) return;

    add_symbol(row, LV_SYMBOL_RIGHT, false);
    lv_obj_set_user_data(row, (void *)&widget->items[index]);
    /* No event bubbling: opening a category must not close the menu. */
    lv_obj_add_event_cb(row, category_clicked_cb, LV_EVENT_CLICKED, obj);
}

static void add_back_row(lv_obj_t * obj, lv_obj_t * list, const band_menu_item_t * category)
{
    lv_obj_t * row = list_item_create(list, category->label, "", NULL);
    if (row == NULL) return;

    add_symbol(row, LV_SYMBOL_LEFT, true);
    lv_obj_add_event_cb(row, back_clicked_cb, LV_EVENT_CLICKED, obj);
}

/* The title uses font_h5, which has no symbol glyphs, so the symbol is a
 * separate label that inherits font_body (which falls back to
 * font_body_symbols for LV_SYMBOL_LEFT/RIGHT). */
static void add_symbol(lv_obj_t * row, const char * symbol, bool leading)
{
    lv_obj_t * parent = row;
    if (!leading) {
        lv_obj_t * trailing = lv_obj_find_by_name(row, "trailing");
        if (trailing) {
            /* container is clickable by default; let taps on it reach the row */
            lv_obj_set_clickable(trailing, false);
            parent = trailing;
        }
    }

    lv_obj_t * label = lv_label_create(parent);
    lv_label_set_text(label, symbol);
    if (leading) lv_obj_move_to_index(label, 0);
}

static void band_clicked_cb(lv_event_t * e)
{
    const char * name = lv_event_get_user_data(e);
    lv_subject_set_string(subject_band, name);
}

static void category_clicked_cb(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_user_data(e);
    lv_obj_t * row = lv_event_get_current_target_obj(e);
    band_menu_t * widget = (band_menu_t *)obj;

    const band_menu_item_t * category = lv_obj_get_user_data(row);
    widget->open_category = (int32_t)(category - widget->items);
    schedule_render(obj);
}

static void back_clicked_cb(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_user_data(e);
    band_menu_t * widget = (band_menu_t *)obj;

    widget->open_category = -1;
    schedule_render(obj);
}

/* Index of the category containing band_name, or -1 if it is a top-level band
 * or not in the menu at all. */
static int32_t find_category_of(const band_menu_t * widget, const char * band_name)
{
    if (band_name == NULL) return -1;
    for (uint16_t c = 0; c < widget->item_count; c++) {
        const band_menu_item_t * category = &widget->items[c];
        if (!is_category(category)) continue;
        for (uint16_t b = 0; b < category->child_count; b++) {
            if (lv_streq(category->children[b].name, band_name)) return c;
        }
    }
    return -1;
}

static bool is_top_level_band(const band_menu_t * widget, const char * band_name)
{
    if (band_name == NULL) return false;
    for (uint16_t i = 0; i < widget->item_count; i++) {
        const band_menu_item_t * item = &widget->items[i];
        if (!is_category(item) && lv_streq(item->name, band_name)) return true;
    }
    return false;
}

/* Checks the row of the current band. At the top level of a two-level menu it
 * checks the category that contains the current band instead. */
static void update_checked(lv_obj_t * obj)
{
    band_menu_t * widget = (band_menu_t *)obj;
    if (widget->band_list == NULL || widget->items == NULL) return;

    const char * current = lv_subject_get_string(subject_band);
    const int32_t current_category = find_category_of(widget, current);

    /* Rows may have just been created; scroll_to_view needs their positions. */
    lv_obj_update_layout(widget->band_list);

    const uint32_t row_count = lv_obj_get_child_count(widget->band_list);
    for (uint32_t i = 0; i < row_count; i++) {
        lv_obj_t * row = lv_obj_get_child(widget->band_list, (int32_t)i);
        const band_menu_item_t * item = lv_obj_get_user_data(row);
        if (item == NULL) continue;   /* back row */

        const bool checked = is_category(item)
                             ? (item - widget->items) == current_category
                             : lv_streq(item->name, current);
        lv_obj_set_checked(row, checked);
        if (checked) lv_obj_scroll_to_view(row, LV_ANIM_OFF);
    }
}

static void subject_band_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    band_menu_t * widget = (band_menu_t *)obj;
    if (widget->items == NULL) return;   /* still showing the XML placeholder rows */

    /* Move to the level that shows the current band, so it is in view the
     * next time the menu opens. A band that isn't in the menu changes nothing. */
    const char * current = lv_subject_get_string(subject);
    int32_t wanted = find_category_of(widget, current);
    if (wanted < 0 && !is_top_level_band(widget, current)) wanted = widget->open_category;

    if (wanted != widget->open_category) {
        widget->open_category = wanted;
        /* Can be called from a row's CLICKED handler, so don't delete rows here. */
        schedule_render(obj);
    }
    else {
        update_checked(obj);
    }
}
