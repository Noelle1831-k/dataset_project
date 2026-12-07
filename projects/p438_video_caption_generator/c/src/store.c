/* Core entity containers, lookup helpers and full-state clone/restore. */

#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_at_capacity(const Store *store) {
    return store->count >= MAX_VIDEOS;
}

int store_find(const Store *store, const char *vid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->videos[i].vid, vid) == 0) {
            return i;
        }
    }
    return -1;
}

int store_has(const Store *store, const char *vid) {
    return store_find(store, vid) >= 0;
}

Video *store_get(Store *store, const char *vid) {
    int index = store_find(store, vid);
    if (index < 0) {
        return NULL;
    }
    return &store->videos[index];
}

int store_put(Store *store, const Video *video) {
    if (store->count >= MAX_VIDEOS) {
        return 0;
    }
    int pos = 0;
    while (pos < store->count && strcmp(store->videos[pos].vid, video->vid) < 0) {
        pos += 1;
    }
    if (pos < store->count && strcmp(store->videos[pos].vid, video->vid) == 0) {
        return 0;
    }
    for (int i = store->count; i > pos; i -= 1) {
        store->videos[i] = store->videos[i - 1];
    }
    store->videos[pos] = *video;
    store->count += 1;
    return 1;
}

int store_drop(Store *store, const char *vid) {
    int index = store_find(store, vid);
    if (index < 0) {
        return 0;
    }
    for (int i = index; i < store->count - 1; i += 1) {
        store->videos[i] = store->videos[i + 1];
    }
    store->count -= 1;
    return 1;
}

void clone_store(Store *dst, const Store *src) {
    *dst = *src;
}

void restore_store(Store *store, const Store *snapshot) {
    *store = *snapshot;
}
