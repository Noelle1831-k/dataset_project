#include "app.h"

static int pp_compare_items(const void *left, const void *right) {
    const Item *const *a = (const Item *const *)left;
    const Item *const *b = (const Item *const *)right;
    return strcmp((*a)->id, (*b)->id);
}

void pp_store_init(Store *state) {
    state->width = 0;
    state->height = 0;
    state->ready = 0;
    state->item_count = 0;
    state->history_count = 0;
}

void pp_reset_canvas(Store *state, int width, int height) {
    state->width = width;
    state->height = height;
    state->ready = 1;
    state->item_count = 0;
    state->history_count = 0;
}

int pp_find_item(const Store *state, const char *id) {
    int i = 0;
    for (i = 0; i < state->item_count; i += 1) {
        if (strcmp(state->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int pp_insert_item(Store *state, const Item *item) {
    if (state->item_count >= PP_MAX_ITEMS) {
        return 0;
    }
    if (pp_find_item(state, item->id) >= 0) {
        return 0;
    }
    state->items[state->item_count] = *item;
    state->item_count += 1;
    return 1;
}

void pp_replace_item(Store *state, const Item *item) {
    int index = pp_find_item(state, item->id);
    if (index >= 0) {
        state->items[index] = *item;
    }
}

int pp_remove_item(Store *state, const char *id) {
    int index = pp_find_item(state, id);
    if (index < 0) {
        return 0;
    }
    if (index + 1 < state->item_count) {
        memmove(&state->items[index], &state->items[index + 1],
                (size_t)(state->item_count - index - 1) * sizeof(Item));
    }
    state->item_count -= 1;
    return 1;
}

int pp_collect_sorted(const Store *state, const Item **out, int cap) {
    int count = state->item_count;
    int i = 0;
    if (count > cap) {
        count = cap;
    }
    for (i = 0; i < count; i += 1) {
        out[i] = &state->items[i];
    }
    qsort(out, (size_t)count, sizeof(const Item *), pp_compare_items);
    return count;
}

long long pp_clipped_area(const Store *state, const Item *item) {
    int left = item->x > 0 ? item->x : 0;
    int top = item->y > 0 ? item->y : 0;
    int right = item->x + item->w;
    int bottom = item->y + item->h;
    int width = 0;
    int height = 0;
    if (right > state->width) {
        right = state->width;
    }
    if (bottom > state->height) {
        bottom = state->height;
    }
    width = right - left;
    height = bottom - top;
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return (long long)width * (long long)height;
}

long long pp_stroke_weight(const Store *state, const Item *item) {
    return pp_clipped_area(state, item) * (long long)item->opacity;
}

int pp_item_matches(const Item *item, const ModifySpec *spec) {
    if (strcmp(spec->field, "layer") == 0) {
        return item->layer == spec->number;
    }
    if (strcmp(spec->field, "x") == 0) {
        return item->x == spec->number;
    }
    if (strcmp(spec->field, "y") == 0) {
        return item->y == spec->number;
    }
    if (strcmp(spec->field, "w") == 0) {
        return item->w == spec->number;
    }
    if (strcmp(spec->field, "h") == 0) {
        return item->h == spec->number;
    }
    if (strcmp(spec->field, "color") == 0) {
        return strcmp(item->color, spec->text) == 0;
    }
    if (strcmp(spec->field, "brush") == 0) {
        return strcmp(item->brush, spec->text) == 0;
    }
    if (strcmp(spec->field, "size") == 0) {
        return item->size == spec->number;
    }
    if (strcmp(spec->field, "opacity") == 0) {
        return item->opacity == spec->number;
    }
    return strcmp(item->blend, spec->text) == 0;
}
