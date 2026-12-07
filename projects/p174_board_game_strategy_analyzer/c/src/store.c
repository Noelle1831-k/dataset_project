#include "app.h"

static int compare_sid(const void *left, const void *right) {
    const Strategy *a = (const Strategy *)left;
    const Strategy *b = (const Strategy *)right;
    if (a->sid < b->sid) {
        return -1;
    }
    if (a->sid > b->sid) {
        return 1;
    }
    return 0;
}

void store_reset(Store *store, int lanes, int capacity) {
    store->lanes = lanes;
    store->capacity = capacity;
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

Strategy *store_find(Store *store, int sid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->items[i].sid == sid) {
            return &store->items[i];
        }
    }
    return NULL;
}

int store_insert(Store *store, const Strategy *strat) {
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    store->items[store->count] = *strat;
    store->count += 1;
    return 1;
}

void store_remove(Store *store, int sid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->items[i].sid == sid) {
            for (int j = i; j + 1 < store->count; j += 1) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return;
        }
    }
}

int store_ordered(const Store *store, Strategy *out) {
    int n = store->count;
    for (int i = 0; i < n; i += 1) {
        out[i] = store->items[i];
    }
    qsort(out, (size_t)n, sizeof(Strategy), compare_sid);
    return n;
}

long store_total_power(const Store *store) {
    long acc = 0;
    for (int i = 0; i < store->count; i += 1) {
        acc += store->items[i].power;
    }
    return acc;
}
