#include "app.h"

int store_find_index(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->routes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Route *store_find(Store *store, const char *id) {
    int index = store_find_index(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->routes[index];
}

int store_add(Store *store, const Route *route) {
    if (store->count >= MAX_ROUTES) {
        return 1;
    }
    if (store_find(store, route->id) != NULL) {
        return 2;
    }
    route_copy(&store->routes[store->count], route);
    store->count += 1;
    return 0;
}

int store_remove(Store *store, const char *id) {
    int index = store_find_index(store, id);
    if (index < 0) {
        return 0;
    }
    for (int i = index; i + 1 < store->count; i += 1) {
        store->routes[i] = store->routes[i + 1];
    }
    store->count -= 1;
    return 1;
}

int store_count(const Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        total += 1;
    }
    return total;
}

int effective_time(const Route *route) {
    long long extra = ((long long)route->duration * route->traffic) / 100;
    return route->duration + (int)extra;
}

void route_copy(Route *dest, const Route *src) {
    strcpy(dest->id, src->id);
    strcpy(dest->origin, src->origin);
    strcpy(dest->destination, src->destination);
    strcpy(dest->mode, src->mode);
    dest->distance = src->distance;
    dest->duration = src->duration;
    dest->cost = src->cost;
    dest->traffic = src->traffic;
}
