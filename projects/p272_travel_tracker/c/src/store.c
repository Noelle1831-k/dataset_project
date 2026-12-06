#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_size(const Store *store) {
    return store->count;
}

static int find_index(const Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->trips[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_has(const Store *store, const char *id) {
    return find_index(store, id) >= 0;
}

Trip *store_get(Store *store, const char *id) {
    int index = find_index(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->trips[index];
}

bool store_add(Store *store, const Trip *trip) {
    if (store->count >= MAX_TRIPS) {
        return false;
    }
    store->trips[store->count] = *trip;
    store->count += 1;
    return true;
}

bool store_put(Store *store, const Trip *trip) {
    int index = find_index(store, trip->id);
    if (index >= 0) {
        store->trips[index] = *trip;
        return true;
    }
    return store_add(store, trip);
}

bool store_remove(Store *store, const char *id) {
    int index = find_index(store, id);
    if (index < 0) {
        return false;
    }
    int pos = index;
    while (pos + 1 < store->count) {
        store->trips[pos] = store->trips[pos + 1];
        pos += 1;
    }
    store->count -= 1;
    return true;
}

static int trip_before(const Trip *left, const Trip *right) {
    if (left->year != right->year) {
        return left->year < right->year;
    }
    return strcmp(left->id, right->id) < 0;
}

int store_ordered(const Store *store, Trip *out, int max) {
    int total = store->count;
    int index = 0;
    if (total > max) {
        total = max;
    }
    while (index < total) {
        out[index] = store->trips[index];
        index += 1;
    }
    int i = 1;
    while (i < total) {
        Trip probe = out[i];
        int j = i - 1;
        while (j >= 0 && trip_before(&probe, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = probe;
        i += 1;
    }
    return total;
}
