#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

Route *store_find(Store *store, int rid) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (store->routes[middle].rid == rid) {
            return &store->routes[middle];
        }
        if (store->routes[middle].rid < rid) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return NULL;
}

int store_has_capacity(const Store *store) {
    return store->count < MAX_ROUTES;
}

void store_insert(Store *store, const Route *route) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->routes[i].rid == route->rid) {
            store->routes[i] = *route;
            return;
        }
    }
    if (store->count >= MAX_ROUTES) {
        return;
    }
    int position = store->count;
    while (position > 0 && store->routes[position - 1].rid > route->rid) {
        store->routes[position] = store->routes[position - 1];
        position -= 1;
    }
    store->routes[position] = *route;
    store->count += 1;
}

void store_remove(Store *store, int rid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->routes[i].rid == rid) {
            for (int j = i; j + 1 < store->count; j += 1) {
                store->routes[j] = store->routes[j + 1];
            }
            store->count -= 1;
            return;
        }
    }
}

int store_city_count(const Store *store) {
    char names[MAX_CITIES][CITY_LEN];
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        const char *pair[2] = {store->routes[i].origin, store->routes[i].dest};
        for (int side = 0; side < 2; side += 1) {
            int found = 0;
            for (int j = 0; j < total; j += 1) {
                if (strcmp(names[j], pair[side]) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found && total < MAX_CITIES) {
                snprintf(names[total], CITY_LEN, "%s", pair[side]);
                total += 1;
            }
        }
    }
    return total;
}
