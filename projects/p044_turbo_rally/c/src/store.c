#include "app.h"

void store_init(Store *store) {
    store_reset(store);
}

void store_reset(Store *store) {
    int i = 0;
    store->initialized = 0;
    store->surface = 0;
    store->weather = 0;
    store->length = 0;
    store->count = 0;
    while (i < CAPACITY) {
        store->vehicles[i].vid[0] = '\0';
        store->vehicles[i].name[0] = '\0';
        store->vehicles[i].power = 0;
        store->vehicles[i].mass = 0;
        store->vehicles[i].tire = 0;
        store->vehicles[i].damage = 0;
        store->vehicles[i].done = 0;
        store->vehicles[i].total_ms = 0;
        store->vehicles[i].status = READY;
        i += 1;
    }
}

int store_stage_seed(const Store *store) {
    long long value = 0;
    if (!store->initialized) {
        return 1;
    }
    value = (long long)store->surface * 7 + store->weather * 13 + 1;
    value = (value * 104729) % 2147483647LL;
    return (int)value;
}

int store_segments_cap(const Store *store) {
    int cap = 0;
    if (!store->initialized) {
        return 0;
    }
    cap = store->length / SEGMENT_METRES;
    if (cap < 1) {
        cap = 1;
    }
    return cap;
}

int store_find(const Store *store, const char *vid) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->vehicles[index].vid, vid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_add(Store *store, const Vehicle *vehicle) {
    if (store->count >= CAPACITY) {
        return 0;
    }
    store->vehicles[store->count] = *vehicle;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *vid) {
    int index = store_find(store, vid);
    int i = 0;
    if (index < 0) {
        return 0;
    }
    i = index;
    while (i + 1 < store->count) {
        store->vehicles[i] = store->vehicles[i + 1];
        i += 1;
    }
    store->count -= 1;
    return 1;
}

int seed_hash(const char *vid) {
    long long h = 0;
    int i = 0;
    while (vid[i] != '\0') {
        h = (h * 31 + vid[i]) % 2147483647LL;
        i += 1;
    }
    return (int)h;
}
