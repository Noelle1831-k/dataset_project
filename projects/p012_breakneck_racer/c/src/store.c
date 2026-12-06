#include "app.h"

void store_reset(Store *store, int capacity) {
    memset(store, 0, sizeof(Store));
    store->capacity = capacity;
    store->initialized = 1;
    store->car_count = 0;
    store->track_count = 0;
    store->race_count = 0;
}

Car *car_find(Store *store, const char *cid) {
    int i = 0;
    while (i < store->car_count) {
        if (strcmp(store->cars[i].cid, cid) == 0) {
            return &store->cars[i];
        }
        i += 1;
    }
    return NULL;
}

Track *track_find(Store *store, const char *tid) {
    int i = 0;
    while (i < store->track_count) {
        if (strcmp(store->tracks[i].tid, tid) == 0) {
            return &store->tracks[i];
        }
        i += 1;
    }
    return NULL;
}

Race *race_find(Store *store, const char *rid) {
    int i = 0;
    while (i < store->race_count) {
        if (strcmp(store->races[i].rid, rid) == 0) {
            return &store->races[i];
        }
        i += 1;
    }
    return NULL;
}

int car_put(Store *store, const Car *car) {
    Car *existing = car_find(store, car->cid);
    if (existing != NULL) {
        memcpy(existing, car, sizeof(Car));
        existing->used = 1;
        return 1;
    }
    if (store->car_count >= store->capacity) {
        return 0;
    }
    memcpy(&store->cars[store->car_count], car, sizeof(Car));
    store->cars[store->car_count].used = 1;
    store->car_count += 1;
    return 1;
}

int track_put(Store *store, const Track *track) {
    Track *existing = track_find(store, track->tid);
    if (existing != NULL) {
        memcpy(existing, track, sizeof(Track));
        existing->used = 1;
        return 1;
    }
    if (store->track_count >= store->capacity) {
        return 0;
    }
    memcpy(&store->tracks[store->track_count], track, sizeof(Track));
    store->tracks[store->track_count].used = 1;
    store->track_count += 1;
    return 1;
}

int race_put(Store *store, const Race *race) {
    Race *existing = race_find(store, race->rid);
    if (existing != NULL) {
        memcpy(existing, race, sizeof(Race));
        existing->used = 1;
        return 1;
    }
    if (store->race_count >= store->capacity) {
        return 0;
    }
    memcpy(&store->races[store->race_count], race, sizeof(Race));
    store->races[store->race_count].used = 1;
    store->race_count += 1;
    return 1;
}
