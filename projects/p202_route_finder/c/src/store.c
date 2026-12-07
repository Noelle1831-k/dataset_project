#include "app.h"

Road *store_get(Store *store, const char *id) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->roads[index].id, id) == 0) {
            return &store->roads[index];
        }
    }
    return NULL;
}

int store_put(Store *store, const Road *road) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->roads[index].id, road->id) == 0) {
            store->roads[index] = *road;
            return 1;
        }
    }
    if (store->count >= MAX_ROADS) {
        return 0;
    }
    store->roads[store->count] = *road;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *id) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->roads[index].id, id) == 0) {
            int move;
            for (move = index; move + 1 < store->count; move += 1) {
                store->roads[move] = store->roads[move + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_count(const Store *store) {
    return store->count;
}
