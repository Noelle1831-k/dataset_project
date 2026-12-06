#include "app.h"

void copy_id(char *target, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < ID_LEN) {
        target[index] = source[index];
        index += 1;
    }
    target[index] = '\0';
}

int store_find_stop(const Store *store, const char *stop_id) {
    for (int index = 0; index < store->stop_count; index += 1) {
        if (strcmp(store->stops[index].id, stop_id) == 0) {
            return index;
        }
    }
    return -1;
}

int store_find_route(const Store *store, const char *route_id) {
    for (int index = 0; index < store->route_count; index += 1) {
        if (strcmp(store->routes[index].id, route_id) == 0) {
            return index;
        }
    }
    return -1;
}

bool store_has_stop(const Store *store, const char *stop_id) {
    return store_find_stop(store, stop_id) >= 0;
}

bool store_has_route(const Store *store, const char *route_id) {
    return store_find_route(store, route_id) >= 0;
}

const Route *store_get_route(const Store *store, const char *route_id) {
    int index = store_find_route(store, route_id);
    if (index < 0) {
        return NULL;
    }
    return &store->routes[index];
}

bool store_add_stop(Store *store, const char *stop_id, int zone) {
    int index = store_find_stop(store, stop_id);
    if (index >= 0) {
        store->stops[index].zone = zone;
        return true;
    }
    if (store->stop_count >= MAX_STOPS) {
        return false;
    }
    copy_id(store->stops[store->stop_count].id, stop_id);
    store->stops[store->stop_count].zone = zone;
    store->stop_count += 1;
    return true;
}

int store_remove_stop(Store *store, const char *stop_id) {
    int index = store_find_stop(store, stop_id);
    if (index < 0) {
        return -1;
    }
    int zone = store->stops[index].zone;
    for (int cursor = index; cursor + 1 < store->stop_count; cursor += 1) {
        store->stops[cursor] = store->stops[cursor + 1];
    }
    store->stop_count -= 1;
    return zone;
}

bool store_add_route(Store *store, const Route *route) {
    int index = store_find_route(store, route->id);
    if (index >= 0) {
        store->routes[index] = *route;
        return true;
    }
    if (store->route_count >= MAX_ROUTES) {
        return false;
    }
    store->routes[store->route_count] = *route;
    store->route_count += 1;
    return true;
}

bool store_remove_route(Store *store, const char *route_id) {
    int index = store_find_route(store, route_id);
    if (index < 0) {
        return false;
    }
    for (int cursor = index; cursor + 1 < store->route_count; cursor += 1) {
        store->routes[cursor] = store->routes[cursor + 1];
    }
    store->route_count -= 1;
    return true;
}

int store_out_degree(const Store *store, const char *stop_id) {
    int count = 0;
    for (int index = 0; index < store->route_count; index += 1) {
        if (strcmp(store->routes[index].from, stop_id) == 0) {
            count += 1;
        }
    }
    return count;
}

int store_in_degree(const Store *store, const char *stop_id) {
    int count = 0;
    for (int index = 0; index < store->route_count; index += 1) {
        if (strcmp(store->routes[index].to, stop_id) == 0) {
            count += 1;
        }
    }
    return count;
}

int store_zone_count(const Store *store) {
    bool seen[100];
    for (int index = 0; index < 100; index += 1) {
        seen[index] = false;
    }
    for (int index = 0; index < store->stop_count; index += 1) {
        seen[store->stops[index].zone] = true;
    }
    int count = 0;
    for (int index = 0; index < 100; index += 1) {
        if (seen[index]) {
            count += 1;
        }
    }
    return count;
}
