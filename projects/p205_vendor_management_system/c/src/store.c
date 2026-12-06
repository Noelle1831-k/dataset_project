#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

int store_index(const Store *store, int id) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (store->items[mid].id == id) {
            return mid;
        }
        if (store->items[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

bool store_has(const Store *store, int id) {
    return store_index(store, id) >= 0;
}

Vendor *store_get(Store *store, int id) {
    int index = store_index(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_reserve(Store *store, int need) {
    if (need <= store->cap) {
        return true;
    }
    int next = store->cap == 0 ? 4 : store->cap;
    while (next < need) {
        next *= 2;
    }
    Vendor *items = (Vendor *)realloc(store->items, sizeof(Vendor) * (size_t)next);
    if (items == NULL) {
        return false;
    }
    store->items = items;
    store->cap = next;
    return true;
}

bool store_put(Store *store, const Vendor *vendor) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (store->items[mid].id < vendor->id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    int pos = low;
    if (pos < store->count && store->items[pos].id == vendor->id) {
        store->items[pos] = *vendor;
        return true;
    }
    if (!store_reserve(store, store->count + 1)) {
        return false;
    }
    memmove(&store->items[pos + 1], &store->items[pos],
            sizeof(Vendor) * (size_t)(store->count - pos));
    store->items[pos] = *vendor;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, int id) {
    int index = store_index(store, id);
    if (index < 0) {
        return false;
    }
    memmove(&store->items[index], &store->items[index + 1],
            sizeof(Vendor) * (size_t)(store->count - index - 1));
    store->count -= 1;
    return true;
}

int store_count(const Store *store) {
    return store->count;
}

int store_tier_count(const Store *store, char tier) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        if (store->items[index].tier == tier) {
            total += 1;
        }
        index += 1;
    }
    return total;
}
