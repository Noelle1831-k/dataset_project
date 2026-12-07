#include "app.h"

int find_plan_index(Store *store, const char *id) {
    int i = 0;
    while (i < store->plan_count) {
        if (strcmp(store->plans[i].id, id) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Plan *find_plan(Store *store, const char *id) {
    int index = find_plan_index(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->plans[index];
}

const char *put_plan(Store *store, const Plan *plan) {
    int index = find_plan_index(store, plan->id);
    if (index >= 0) {
        store->plans[index] = *plan;
        return NULL;
    }
    if (store->plan_count >= MAX_PLANS) {
        return "FULL";
    }
    store->plans[store->plan_count] = *plan;
    store->plan_count += 1;
    return NULL;
}

const char *remove_plan(Store *store, const char *id) {
    int index = find_plan_index(store, id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    int i = index;
    while (i + 1 < store->plan_count) {
        store->plans[i] = store->plans[i + 1];
        i += 1;
    }
    store->plan_count -= 1;
    return NULL;
}

int find_trip_index(Store *store, const char *id) {
    int i = 0;
    while (i < store->trip_count) {
        if (strcmp(store->trips[i].id, id) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Trip *find_trip(Store *store, const char *id) {
    int index = find_trip_index(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->trips[index];
}

const char *add_trip(Store *store, const Trip *trip) {
    if (find_trip_index(store, trip->id) >= 0) {
        return "DUPLICATE";
    }
    if (store->trip_count >= MAX_TRIPS) {
        return "FULL";
    }
    store->trips[store->trip_count] = *trip;
    store->trip_count += 1;
    return NULL;
}

const char *remove_trip(Store *store, const char *id) {
    int index = find_trip_index(store, id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    int i = index;
    while (i + 1 < store->trip_count) {
        store->trips[i] = store->trips[i + 1];
        i += 1;
    }
    store->trip_count -= 1;
    return NULL;
}
