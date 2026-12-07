#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->car_count = 0;
    store->track_count = 0;
    store->lap_count = 0;
    store->seq = 0;
}

void stack_init(UndoStack *stack) {
    memset(stack, 0, sizeof(UndoStack));
    stack->count = 0;
}

Car *find_car(Store *store, const char *cid) {
    for (int i = 0; i < store->car_count; i += 1) {
        if (strcmp(store->cars[i].cid, cid) == 0) {
            return &store->cars[i];
        }
    }
    return NULL;
}

Track *find_track(Store *store, const char *tid) {
    for (int i = 0; i < store->track_count; i += 1) {
        if (strcmp(store->tracks[i].tid, tid) == 0) {
            return &store->tracks[i];
        }
    }
    return NULL;
}

int car_index(const Store *store, const char *cid) {
    for (int i = 0; i < store->car_count; i += 1) {
        if (strcmp(store->cars[i].cid, cid) == 0) {
            return i;
        }
    }
    return -1;
}

const char *add_car(Store *store, const Car *car) {
    if (store->car_count >= MAX_CARS) {
        return "ERR CAP";
    }
    if (find_car(store, car->cid) != NULL) {
        return "ERR DUP_ID";
    }
    store->cars[store->car_count] = *car;
    store->car_count += 1;
    return NULL;
}

const char *add_track(Store *store, const Track *track) {
    if (store->track_count >= MAX_TRACKS) {
        return "ERR CAP";
    }
    if (find_track(store, track->tid) != NULL) {
        return "ERR DUP_ID";
    }
    store->tracks[store->track_count] = *track;
    store->track_count += 1;
    return NULL;
}

const char *add_lap(Store *store, const Lap *lap) {
    if (store->lap_count >= MAX_LAPS) {
        return "ERR CAP";
    }
    store->seq += 1;
    store->laps[store->lap_count] = *lap;
    store->laps[store->lap_count].seq = store->seq;
    store->lap_count += 1;
    return NULL;
}

int drop_car(Store *store, const char *cid) {
    int idx = car_index(store, cid);
    if (idx < 0) {
        return 0;
    }
    for (int i = idx; i + 1 < store->car_count; i += 1) {
        store->cars[i] = store->cars[i + 1];
    }
    store->car_count -= 1;
    return 1;
}

int drop_track(Store *store, const char *tid) {
    for (int i = 0; i < store->track_count; i += 1) {
        if (strcmp(store->tracks[i].tid, tid) == 0) {
            for (int j = i; j + 1 < store->track_count; j += 1) {
                store->tracks[j] = store->tracks[j + 1];
            }
            store->track_count -= 1;
            return 1;
        }
    }
    return 0;
}

int pop_lap(Store *store, Lap *out) {
    if (store->lap_count == 0) {
        return 0;
    }
    *out = store->laps[store->lap_count - 1];
    store->lap_count -= 1;
    return 1;
}
