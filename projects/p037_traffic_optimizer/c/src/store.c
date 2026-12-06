#include "app.h"

int store_find(const struct Store *store, int road_id) {
    int i = store->count - 1;
    while (i >= 0) {
        if (store->roads[i].active && store->roads[i].road_id == road_id) {
            return i;
        }
        i -= 1;
    }
    return -1;
}

int store_find_any(const struct Store *store, int road_id) {
    int i = store->count - 1;
    while (i >= 0) {
        if (store->roads[i].road_id == road_id) {
            return i;
        }
        i -= 1;
    }
    return -1;
}

int store_add(struct Store *store, const struct Road *road) {
    int index = store->count;
    if (index >= MAX_ROADS) {
        return -1;
    }
    store->roads[index] = *road;
    store->count += 1;
    return index;
}

void store_deactivate(struct Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return;
    }
    store->roads[index].active = false;
}

void store_activate(struct Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return;
    }
    store->roads[index].active = true;
}
