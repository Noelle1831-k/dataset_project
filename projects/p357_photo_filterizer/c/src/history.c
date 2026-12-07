#include "app.h"

bool push_snapshot(Store *store, int index) {
    History *history = store_stack(store, index);
    if (history == NULL) {
        return false;
    }
    if (history->length >= MAX_HISTORY) {
        return false;
    }
    Image *image = &store->items[index];
    if (history->length >= history->capacity) {
        int grown = history->capacity == 0 ? 4 : history->capacity * 2;
        Snapshot *block = (Snapshot *)realloc(history->entries, sizeof(Snapshot) * (size_t)grown);
        if (block == NULL) {
            return false;
        }
        history->entries = block;
        history->capacity = grown;
    }
    Snapshot *snap = &history->entries[history->length];
    snap->length = image->count * CHANNELS;
    snap->pixels = (int *)malloc(sizeof(int) * (size_t)snap->length);
    if (snap->pixels == NULL) {
        return false;
    }
    memcpy(snap->pixels, image->pixels, sizeof(int) * (size_t)snap->length);
    strncpy(snap->last_filter, image->last_filter, sizeof(snap->last_filter) - 1);
    snap->last_filter[sizeof(snap->last_filter) - 1] = '\0';
    snap->applied = image->applied;
    history->length += 1;
    return true;
}

bool undo_snapshot(Store *store, int index, int *remaining) {
    History *history = store_stack(store, index);
    if (history == NULL || history->length == 0) {
        return false;
    }
    Snapshot *snap = &history->entries[history->length - 1];
    Image *image = &store->items[index];
    if (snap->length == image->count * CHANNELS) {
        memcpy(image->pixels, snap->pixels, sizeof(int) * (size_t)snap->length);
    }
    strncpy(image->last_filter, snap->last_filter, sizeof(image->last_filter) - 1);
    image->last_filter[sizeof(image->last_filter) - 1] = '\0';
    image->applied = snap->applied;
    free(snap->pixels);
    snap->pixels = NULL;
    history->length -= 1;
    *remaining = history->length;
    return true;
}
