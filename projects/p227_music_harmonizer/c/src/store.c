#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

Track *store_find(Store *store, const char *track_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->tracks[index].id, track_id) == 0) {
            return &store->tracks[index];
        }
        index += 1;
    }
    return NULL;
}

int store_append(Store *store, const Track *track) {
    if (store->count >= MAX_TRACKS) {
        return 0;
    }
    store->tracks[store->count] = *track;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *track_id) {
    int found = -1;
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->tracks[index].id, track_id) == 0) {
            found = index;
            break;
        }
        index += 1;
    }
    if (found < 0) {
        return 0;
    }
    index = found;
    while (index + 1 < store->count) {
        store->tracks[index] = store->tracks[index + 1];
        index += 1;
    }
    store->count -= 1;
    return 1;
}

Store *store_clone(const Store *store) {
    Store *copy = (Store *)malloc(sizeof(Store));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, store, sizeof(Store));
    return copy;
}

void store_restore(Store *store, const Store *snapshot) {
    memcpy(store, snapshot, sizeof(Store));
}

int store_total_notes(const Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        total += store->tracks[index].note_count;
        index += 1;
    }
    return total;
}

int store_total_harmony(const Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        total += store->tracks[index].harmony_count;
        index += 1;
    }
    return total;
}
