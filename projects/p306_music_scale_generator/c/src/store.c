#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->sequence = 0;
}

int store_find(const Store *store, const char *scale_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].scale_id, scale_id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_put(Store *store, const Scale *scale) {
    int found = store_find(store, scale->scale_id);
    if (found >= 0) {
        store->items[found] = *scale;
        return true;
    }
    if (store->count >= STORE_CAPACITY) {
        return false;
    }
    store->items[store->count] = *scale;
    store->count += 1;
    store->sequence += 1;
    return true;
}

bool store_remove(Store *store, const char *scale_id) {
    int found = store_find(store, scale_id);
    if (found < 0) {
        return false;
    }
    int last = store->count - 1;
    if (found != last) {
        store->items[found] = store->items[last];
    }
    store->count = last;
    return true;
}

int store_sorted_indices(const Store *store, int *out) {
    int n = store->count;
    for (int index = 0; index < n; index += 1) {
        out[index] = index;
    }
    for (int index = 1; index < n; index += 1) {
        int key = out[index];
        int pos = index - 1;
        while (pos >= 0 && strcmp(store->items[out[pos]].scale_id,
                                   store->items[key].scale_id) > 0) {
            out[pos + 1] = out[pos];
            pos -= 1;
        }
        out[pos + 1] = key;
    }
    return n;
}

int scale_span(const Scale *scale) {
    return scale->pattern[scale->degrees - 1];
}
