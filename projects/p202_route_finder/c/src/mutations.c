#include "app.h"

const char *add_road(Store *store, History *history, const Road *road) {
    if (road->a == road->b) {
        return "DOMAIN";
    }
    if (store_get(store, road->id) != NULL) {
        return "DUPLICATE";
    }
    if (store_count(store) >= MAX_ROADS) {
        return "LIMIT";
    }
    if (!store_put(store, road)) {
        return "LIMIT";
    }
    record_action(history, 0, road);
    return NULL;
}

const char *update_road(Store *store, History *history, const Road *update) {
    Road *road = store_get(store, update->id);
    Road previous;
    if (road == NULL) {
        return "NOT_FOUND";
    }
    previous = *road;
    road->distance = update->distance;
    road->traffic = update->traffic;
    road->quality = update->quality;
    record_action(history, 1, &previous);
    return NULL;
}

const char *delete_road(Store *store, History *history, const char *id) {
    Road *road = store_get(store, id);
    Road previous;
    if (road == NULL) {
        return "NOT_FOUND";
    }
    previous = *road;
    if (!store_remove(store, id)) {
        return "NOT_FOUND";
    }
    record_action(history, 2, &previous);
    return NULL;
}
