#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_find(const Store *store, int iid) {
    int lo = 0;
    int hi = store->count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int cur = store->items[mid].iid;
        if (cur == iid) {
            return mid;
        }
        if (cur < iid) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

int store_insert(Store *store, const Item *item) {
    if (store->count >= STORE_CAPACITY) {
        return -1;
    }
    int pos = store->count;
    for (int i = 0; i < store->count; i += 1) {
        if (store->items[i].iid > item->iid) {
            pos = i;
            break;
        }
    }
    for (int i = store->count; i > pos; i -= 1) {
        store->items[i] = store->items[i - 1];
    }
    store->items[pos] = *item;
    store->count += 1;
    return 0;
}

bool store_remove_at(Store *store, int idx, Item *out) {
    if (idx < 0 || idx >= store->count) {
        return false;
    }
    *out = store->items[idx];
    for (int i = idx; i < store->count - 1; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return true;
}

int store_count(const Store *store) {
    return store->count;
}
