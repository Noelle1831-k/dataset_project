#include "app.h"

static int compare_ids(const void *left, const void *right) {
    const Song *a = *(const Song *const *)left;
    const Song *b = *(const Song *const *)right;
    return strcmp(a->id, b->id);
}

int store_size(const Store *store) {
    return store->count;
}

Song *store_get(Store *store, const char *id) {
    int index;
    for (index = 0; index < store->count; index++) {
        if (strcmp(store->songs[index].id, id) == 0) {
            return &store->songs[index];
        }
    }
    return NULL;
}

int store_put(Store *store, const Song *song) {
    int index;
    for (index = 0; index < store->count; index++) {
        if (strcmp(store->songs[index].id, song->id) == 0) {
            store->songs[index] = *song;
            return 1;
        }
    }
    if (store->count >= MAX_SONGS) {
        return 0;
    }
    store->songs[store->count] = *song;
    store->count++;
    return 1;
}

int store_remove(Store *store, const char *id) {
    int index;
    for (index = 0; index < store->count; index++) {
        if (strcmp(store->songs[index].id, id) == 0) {
            int move;
            for (move = index; move + 1 < store->count; move++) {
                store->songs[move] = store->songs[move + 1];
            }
            store->count--;
            return 1;
        }
    }
    return 0;
}

int store_all(Store *store, Song **out) {
    int index;
    for (index = 0; index < store->count; index++) {
        out[index] = &store->songs[index];
    }
    if (store->count > 1) {
        qsort(out, (size_t)store->count, sizeof(Song *), compare_ids);
    }
    return store->count;
}

void store_snapshot(const Store *store, Store *out) {
    *out = *store;
}

void store_restore(Store *store, const Store *saved) {
    *store = *saved;
}
