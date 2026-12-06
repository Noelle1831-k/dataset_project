#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_find(const Store *store, const char *rid) {
    int lo = 0;
    int hi = store->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int cmp = strcmp(rid, store->items[mid].rid);
        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return -1;
}

Receipt *store_get(Store *store, const char *rid) {
    int index = store_find(store, rid);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_full(const Store *store) {
    return store->count >= CAPACITY;
}

bool store_insert(Store *store, const Receipt *receipt) {
    if (store_full(store) || store_find(store, receipt->rid) >= 0) {
        return false;
    }
    int pos = 0;
    while (pos < store->count &&
           strcmp(store->items[pos].rid, receipt->rid) < 0) {
        pos++;
    }
    for (int i = store->count; i > pos; i--) {
        store->items[i] = store->items[i - 1];
    }
    store->items[pos] = *receipt;
    store->count++;
    return true;
}

bool store_remove(Store *store, const char *rid) {
    int index = store_find(store, rid);
    if (index < 0) {
        return false;
    }
    for (int i = index; i < store->count - 1; i++) {
        store->items[i] = store->items[i + 1];
    }
    store->count--;
    return true;
}
