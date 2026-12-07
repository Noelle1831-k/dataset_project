#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->capacity = 8;
    store->items = calloc((size_t)store->capacity, sizeof(Asset));
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

int store_count(const Store *store) {
    return store->count;
}

Asset *store_get(Store *store, const char *asset_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].asset_id, asset_id) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

int store_insert(Store *store, const Asset *asset) {
    if (store_get(store, asset->asset_id) != NULL) {
        return 0;
    }
    if (store->count >= store->capacity) {
        int next_capacity = store->capacity * 2;
        Asset *next = realloc(store->items, (size_t)next_capacity * sizeof(Asset));
        if (next == NULL) {
            return 0;
        }
        store->items = next;
        store->capacity = next_capacity;
    }
    store->items[store->count] = *asset;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *asset_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].asset_id, asset_id) == 0) {
            for (int shift = index; shift + 1 < store->count; shift += 1) {
                store->items[shift] = store->items[shift + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

Snapshot store_snapshot(const Store *store) {
    Snapshot snapshot;
    snapshot.count = store->count;
    snapshot.items = NULL;
    if (snapshot.count > 0) {
        snapshot.items = malloc((size_t)snapshot.count * sizeof(Asset));
        if (snapshot.items != NULL) {
            memcpy(snapshot.items, store->items,
                   (size_t)snapshot.count * sizeof(Asset));
        } else {
            snapshot.count = 0;
        }
    }
    return snapshot;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

void store_restore(Store *store, const Snapshot *snapshot) {
    int capacity = snapshot->count > 0 ? snapshot->count : 8;
    Asset *next = calloc((size_t)capacity, sizeof(Asset));
    if (next == NULL) {
        return;
    }
    if (snapshot->count > 0) {
        memcpy(next, snapshot->items, (size_t)snapshot->count * sizeof(Asset));
    }
    free(store->items);
    store->items = next;
    store->count = snapshot->count;
    store->capacity = capacity;
}
