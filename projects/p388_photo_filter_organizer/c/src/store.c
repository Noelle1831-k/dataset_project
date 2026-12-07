#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_find(const Store *store, int fid) {
    for (int idx = 0; idx < store->count; idx += 1) {
        if (store->items[idx].id == fid) {
            return idx;
        }
    }
    return -1;
}

Filter *store_find_ptr(Store *store, int fid) {
    int idx = store_find(store, fid);
    if (idx < 0) {
        return NULL;
    }
    return &store->items[idx];
}

int store_add(Store *store, const Filter *record) {
    if (store->count >= MAX_FILTERS) {
        return 0;
    }
    store->items[store->count] = *record;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int fid) {
    int idx = store_find(store, fid);
    if (idx < 0) {
        return 0;
    }
    for (int pos = idx; pos + 1 < store->count; pos += 1) {
        store->items[pos] = store->items[pos + 1];
    }
    store->count -= 1;
    return 1;
}

void store_clone(Store *dest, const Store *src) {
    memcpy(dest, src, sizeof(Store));
}

int store_count(const Store *store) {
    return store->count;
}
