#include "app.h"

int store_index(Store *store, const char *step_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->steps[index].id, step_id) == 0) {
            return index;
        }
    }
    return -1;
}

int store_full(Store *store) {
    return store->count >= MAX_STEPS;
}

Step *store_get(Store *store, const char *step_id) {
    int index = store_index(store, step_id);
    if (index < 0) {
        return NULL;
    }
    return &store->steps[index];
}

int store_beats(Store *store) {
    int total = 0;
    for (int index = 0; index < store->count; index += 1) {
        total += store->steps[index].beats;
    }
    return total;
}

void store_snapshot(Store *store, Snapshot *snap) {
    snap->bpm = store->bpm;
    snap->shift = store->shift;
    snap->count = store->count;
    for (int index = 0; index < store->count; index += 1) {
        snap->steps[index] = store->steps[index];
    }
}

void store_restore(Store *store, Snapshot *snap) {
    store->bpm = snap->bpm;
    store->shift = snap->shift;
    store->count = snap->count;
    for (int index = 0; index < snap->count; index += 1) {
        store->steps[index] = snap->steps[index];
    }
}
