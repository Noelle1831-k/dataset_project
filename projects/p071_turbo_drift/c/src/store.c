#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(*store));
    store->ready = false;
}

void store_reset(Store *store, int track, int grip) {
    store_init(store);
    store->ready = true;
    store->track = track;
    store->grip = grip;
}

Car *find_car(Store *store, const char *id) {
    for (int i = 0; i < store->car_count; ++i) {
        if (strcmp(store->cars[i].id, id) == 0) {
            return &store->cars[i];
        }
    }
    return NULL;
}

void ordered_cars(const Store *store, Car *out, int *count) {
    int total = store->car_count;
    for (int i = 0; i < total; ++i) {
        out[i] = store->cars[i];
    }
    for (int i = 1; i < total; ++i) {
        Car key = out[i];
        int pos = i;
        while (pos > 0 && strcmp(out[pos - 1].id, key.id) > 0) {
            out[pos] = out[pos - 1];
            pos -= 1;
        }
        out[pos] = key;
    }
    *count = total;
}

int add_car(Store *store, const char *id, int power, int grip, int *created) {
    Car *car = find_car(store, id);
    *created = 0;
    if (car == NULL) {
        if (store->car_count >= MAX_CARS) {
            return 0;
        }
        car = &store->cars[store->car_count];
        store->car_count += 1;
        strncpy(car->id, id, ID_LEN - 1);
        car->id[ID_LEN - 1] = '\0';
        car->best = 0;
        car->runs = 0;
        *created = 1;
    }
    car->power = power;
    car->grip = grip;
    return 1;
}

int remove_car(Store *store, const char *id) {
    for (int i = 0; i < store->car_count; ++i) {
        if (strcmp(store->cars[i].id, id) != 0) {
            continue;
        }
        if (strcmp(store->active, id) == 0) {
            return -1;
        }
        for (int j = i + 1; j < store->car_count; ++j) {
            store->cars[j - 1] = store->cars[j];
        }
        store->car_count -= 1;
        return 1;
    }
    return 0;
}

void make_snapshot(const Store *store, const Car *car, Snapshot *snapshot) {
    snapshot->pos = store->pos;
    snapshot->score = store->score;
    snapshot->combo = store->combo;
    snapshot->tire = store->tire;
    snapshot->seq = store->seq;
    snapshot->event_count = store->event_count;
    strncpy(snapshot->car_id, car->id, ID_LEN - 1);
    snapshot->car_id[ID_LEN - 1] = '\0';
    snapshot->best = car->best;
    snapshot->runs = car->runs;
}

void push_snapshot(Store *store, const Snapshot *snapshot) {
    if (store->history_count >= MAX_HISTORY) {
        for (int i = 1; i < store->history_count; ++i) {
            store->history[i - 1] = store->history[i];
        }
        store->history_count -= 1;
    }
    store->history[store->history_count] = *snapshot;
    store->history_count += 1;
}

void restore_snapshot(Store *store, const Snapshot *snapshot) {
    store->pos = snapshot->pos;
    store->score = snapshot->score;
    store->combo = snapshot->combo;
    store->tire = snapshot->tire;
    store->seq = snapshot->seq;
    if (store->event_count > snapshot->event_count) {
        store->event_count = snapshot->event_count;
    }
    Car *car = find_car(store, snapshot->car_id);
    if (car != NULL) {
        car->best = snapshot->best;
        car->runs = snapshot->runs;
    }
}
