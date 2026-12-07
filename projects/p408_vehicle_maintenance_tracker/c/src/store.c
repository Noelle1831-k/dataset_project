#include "app.h"

static bool ensure_vehicles(Store *store) {
    if (store->count < store->cap) {
        return true;
    }
    int next_cap = store->cap == 0 ? 8 : store->cap * 2;
    Vehicle *grown = (Vehicle *)realloc(store->vehicles,
                                        sizeof(Vehicle) * (size_t)next_cap);
    if (grown == NULL) {
        return false;
    }
    store->vehicles = grown;
    store->cap = next_cap;
    return true;
}

void store_init(Store *store) {
    store->vehicles = NULL;
    store->count = 0;
    store->cap = 0;
    store->actions = NULL;
    store->action_count = 0;
    store->action_cap = 0;
    store->next_seq = 1;
}

void store_free(Store *store) {
    int i = 0;
    while (i < store->count) {
        free(store->vehicles[i].events);
        i++;
    }
    free(store->vehicles);
    free(store->actions);
    store->vehicles = NULL;
    store->actions = NULL;
    store->count = 0;
    store->action_count = 0;
}

Vehicle *store_find(Store *store, const char *vid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->vehicles[i].vid, vid) == 0) {
            return &store->vehicles[i];
        }
        i++;
    }
    return NULL;
}

Vehicle *store_create(Store *store, const char *vid, long long interval,
                      long long odo) {
    if (!ensure_vehicles(store)) {
        return NULL;
    }
    Vehicle *vehicle = &store->vehicles[store->count];
    memset(vehicle, 0, sizeof(Vehicle));
    snprintf(vehicle->vid, sizeof(vehicle->vid), "%s", vid);
    vehicle->interval = interval;
    vehicle->odometer = odo;
    vehicle->last_service = 0;
    vehicle->next_due = interval;
    vehicle->total_cost = 0;
    vehicle->service_count = 0;
    store->count++;
    return vehicle;
}

bool store_remove(Store *store, const char *vid) {
    int index = -1;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->vehicles[i].vid, vid) == 0) {
            index = i;
            break;
        }
        i++;
    }
    if (index < 0) {
        return false;
    }
    free(store->vehicles[index].events);
    int j = index;
    while (j < store->count - 1) {
        store->vehicles[j] = store->vehicles[j + 1];
        j++;
    }
    store->count--;
    return true;
}

Vehicle *store_at(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return NULL;
    }
    return &store->vehicles[index];
}

int store_count(const Store *store) {
    return store->count;
}

long long store_next_seq(Store *store) {
    long long value = store->next_seq;
    store->next_seq++;
    return value;
}
