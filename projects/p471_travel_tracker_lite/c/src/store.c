#include "app.h"

/* In-memory trip container, lookup index and derived status predicates. */

void store_init(Store *store) {
    store->count = 0;
    store->depth = 0;
    memset(store->trips, 0, sizeof(store->trips));
}

int find_index(const Store *store, const char *tid) {
    int idx = 0;
    while (idx < store->count) {
        if (strcmp(store->trips[idx].id, tid) == 0) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

Trip *get_trip(Store *store, const char *tid) {
    int idx = find_index(store, tid);
    if (idx < 0) {
        return NULL;
    }
    return &store->trips[idx];
}

void clone_trip(const Trip *src, Trip *dst) {
    *dst = *src;
}

bool add_trip(Store *store, const Trip *trip) {
    if (store->count >= MAX_TRIPS) {
        return false;
    }
    clone_trip(trip, &store->trips[store->count]);
    store->count += 1;
    return true;
}

bool remove_at(Store *store, int idx) {
    if (idx < 0 || idx >= store->count) {
        return false;
    }
    for (int i = idx; i + 1 < store->count; i += 1) {
        clone_trip(&store->trips[i + 1], &store->trips[i]);
    }
    store->count -= 1;
    return true;
}

const char *status_of(const Trip *trip) {
    if (trip->end < TODAY) {
        return "PAST";
    }
    if (trip->start > TODAY) {
        return "FUTURE";
    }
    return "ACTIVE";
}

int duration_of(const Trip *trip) {
    return trip->end - trip->start + 1;
}

bool is_flagged(const Trip *trip) {
    if (trip->budget > FLAG_BUDGET) {
        return true;
    }
    if (trip->score < FLAG_SCORE) {
        return true;
    }
    if (trip->start > TODAY && trip->start - TODAY <= FLAG_HORIZON) {
        return true;
    }
    return false;
}
