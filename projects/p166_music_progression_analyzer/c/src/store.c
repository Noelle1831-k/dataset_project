#include "app.h"

const int QUALITY_TENSION[7] = {0, 1, 3, 4, 2, 2, 1};
const int MAJOR_SCALE[7] = {0, 2, 4, 5, 7, 9, 11};
const int MINOR_SCALE[7] = {0, 2, 3, 5, 7, 8, 10};

void track_copy(Track *dst, const Track *src) {
    memcpy(dst->tid, src->tid, ID_MAX);
    dst->root = src->root;
    memcpy(dst->mode, src->mode, sizeof(dst->mode));
    dst->tempo = src->tempo;
    dst->len = src->len;
    int i = 0;
    while (i < src->len) {
        dst->chords[i] = src->chords[i];
        i += 1;
    }
}

Track *store_get(Store *store, const char *tid) {
    int i = 0;
    while (i < MAX_TRACKS) {
        if (store->occupied[i] && strcmp(store->slots[i].tid, tid) == 0) {
            return &store->slots[i];
        }
        i += 1;
    }
    return NULL;
}

int store_count(Store *store) {
    return store->order_count;
}

Track *store_put(Store *store, const Track *track) {
    Track *existing = store_get(store, track->tid);
    if (existing != NULL) {
        track_copy(existing, track);
        return existing;
    }
    int slot = -1;
    int i = 0;
    while (i < MAX_TRACKS) {
        if (!store->occupied[i]) {
            slot = i;
            break;
        }
        i += 1;
    }
    if (slot < 0 || store->order_count >= MAX_TRACKS) {
        return NULL;
    }
    track_copy(&store->slots[slot], track);
    store->occupied[slot] = 1;
    memcpy(store->order[store->order_count], track->tid, ID_MAX);
    store->order_count += 1;
    return &store->slots[slot];
}

void store_remove(Store *store, const char *tid) {
    Track *existing = store_get(store, tid);
    if (existing == NULL) {
        return;
    }
    int slot = (int)(existing - store->slots);
    store->occupied[slot] = 0;
    int at = -1;
    int i = 0;
    while (i < store->order_count) {
        if (strcmp(store->order[i], tid) == 0) {
            at = i;
            break;
        }
        i += 1;
    }
    if (at >= 0) {
        i = at;
        while (i + 1 < store->order_count) {
            memcpy(store->order[i], store->order[i + 1], ID_MAX);
            i += 1;
        }
        store->order_count -= 1;
    }
}

void store_restore(Store *store, const char *tid, int has_snapshot, const Track *snapshot) {
    if (!has_snapshot || snapshot == NULL) {
        store_remove(store, tid);
        return;
    }
    store_put(store, snapshot);
}
