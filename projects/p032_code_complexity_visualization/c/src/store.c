#include "app.h"

void store_init(App *state) {
    state->count = 0;
    state->undo_count = 0;
}

Item *find_item(App *state, int id) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->items[index].id == id) {
            return &state->items[index];
        }
    }
    return NULL;
}

Item *insert_item(App *state, const Item *item) {
    if (state->count >= MAX_ITEMS) {
        return NULL;
    }
    state->items[state->count] = *item;
    state->count += 1;
    return &state->items[state->count - 1];
}

void remove_item(App *state, int id) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->items[index].id == id) {
            int tail = state->count - index - 1;
            if (tail > 0) {
                memmove(&state->items[index], &state->items[index + 1],
                        (size_t)tail * sizeof(Item));
            }
            state->count -= 1;
            return;
        }
    }
}

int collect_children(App *state, int id, Item **out) {
    int found = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (state->items[index].parent == id) {
            out[found] = &state->items[index];
            found += 1;
        }
    }
    return found;
}

int has_children(App *state, int id) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->items[index].parent == id) {
            return 1;
        }
    }
    return 0;
}

int depth_of(App *state, int id) {
    int depth = 1;
    Item *cursor = find_item(state, id);
    int seen = 0;
    while (cursor != NULL && cursor->parent != 0 && seen <= state->count) {
        cursor = find_item(state, cursor->parent);
        depth += 1;
        seen += 1;
    }
    return depth;
}
