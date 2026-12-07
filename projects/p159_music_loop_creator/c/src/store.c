#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->tempo = 120;
}

int store_find(Store *store, const char *id) {
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int store_has(Store *store, const char *id) {
    return store_find(store, id) >= 0;
}

Track *store_get(Store *store, const char *id) {
    int index = store_find(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

int store_put(Store *store, const Track *track) {
    int index = store_find(store, track->id);
    if (index >= 0) {
        store->items[index] = *track;
        return 1;
    }
    if (store->count >= MAX_TRACKS) {
        return 0;
    }
    store->items[store->count] = *track;
    store->count++;
    return 1;
}

int store_remove(Store *store, const char *id) {
    int index = store_find(store, id);
    if (index < 0) {
        return 0;
    }
    if (index + 1 < store->count) {
        memmove(&store->items[index], &store->items[index + 1],
                sizeof(Track) * (size_t)(store->count - index - 1));
    }
    store->count--;
    return 1;
}

int store_count(Store *store) {
    return store->count;
}

int store_is_full(Store *store) {
    return store->count >= MAX_TRACKS;
}
