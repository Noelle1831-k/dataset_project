#include "app.h"

static bool ensure_capacity(Store *store, int needed) {
    Track *grown = NULL;
    int next = store->capacity;
    if (needed <= store->capacity) {
        return true;
    }
    if (next < 8) {
        next = 8;
    }
    while (next < needed) {
        next *= 2;
    }
    grown = (Track *)realloc(store->tracks, (size_t)next * sizeof(Track));
    if (grown == NULL) {
        return false;
    }
    store->tracks = grown;
    store->capacity = next;
    return true;
}

void store_init(Store *store) {
    store->tracks = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->tracks);
    store->tracks = NULL;
    store->count = 0;
    store->capacity = 0;
}

int store_count(const Store *store) {
    return store->count;
}

bool store_has(const Store *store, int track_id) {
    int index = 0;
    for (index = 0; index < store->count; index += 1) {
        if (store->tracks[index].id == track_id) {
            return true;
        }
    }
    return false;
}

Track *store_get(Store *store, int track_id) {
    int index = 0;
    for (index = 0; index < store->count; index += 1) {
        if (store->tracks[index].id == track_id) {
            return &store->tracks[index];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Track *track) {
    int position = 0;
    int index = 0;
    if (store_has(store, track->id)) {
        return false;
    }
    if (!ensure_capacity(store, store->count + 1)) {
        return false;
    }
    while (position < store->count && store->tracks[position].id < track->id) {
        position += 1;
    }
    for (index = store->count; index > position; index -= 1) {
        store->tracks[index] = store->tracks[index - 1];
    }
    store->tracks[position] = *track;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, int track_id) {
    int position = 0;
    int index = 0;
    while (position < store->count && store->tracks[position].id != track_id) {
        position += 1;
    }
    if (position >= store->count) {
        return false;
    }
    for (index = position; index + 1 < store->count; index += 1) {
        store->tracks[index] = store->tracks[index + 1];
    }
    store->count -= 1;
    return true;
}
