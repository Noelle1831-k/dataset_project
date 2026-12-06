#include "app.h"

void track_init(Track *track, const char *id, const char *instrument, int tempo,
                int start, int duration, int volume, int muted) {
    snprintf(track->id, sizeof(track->id), "%s", id);
    snprintf(track->instrument, sizeof(track->instrument), "%s", instrument);
    track->tempo = tempo;
    track->start = start;
    track->duration = duration;
    track->volume = volume;
    track->muted = muted;
}

int track_score(const Track *track) {
    int base = (track->duration / 100) * track->tempo;
    if (track->muted == 1) {
        return base;
    }
    return base + track->volume * 10;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

static int store_reserve(Store *store, int needed) {
    Track *grown = NULL;
    int capacity = store->capacity;
    if (needed <= capacity) {
        return 1;
    }
    if (capacity == 0) {
        capacity = 8;
    }
    while (capacity < needed) {
        capacity = capacity * 2;
    }
    grown = (Track *)realloc(store->items, (size_t)capacity * sizeof(Track));
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->capacity = capacity;
    return 1;
}

int store_add(Store *store, const Track *track) {
    int i = 0;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, track->id) == 0) {
            return 0;
        }
    }
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    store->items[store->count] = *track;
    store->count += 1;
    return 1;
}

Track *store_get(Store *store, const char *id) {
    int i = 0;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

int store_remove(Store *store, const char *id, Track *out) {
    int i = 0;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, id) == 0) {
            int j = 0;
            *out = store->items[i];
            for (j = i; j + 1 < store->count; j++) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_copy_all(Store *store, Track **rows) {
    Track *copy = NULL;
    *rows = NULL;
    if (store->count == 0) {
        return 0;
    }
    copy = (Track *)malloc((size_t)store->count * sizeof(Track));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, store->items, (size_t)store->count * sizeof(Track));
    *rows = copy;
    return store->count;
}
