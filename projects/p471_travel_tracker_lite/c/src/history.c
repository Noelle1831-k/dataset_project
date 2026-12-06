#include "app.h"

/* Bounded snapshot stack used for multi-step rollback. */

bool hist_push(Store *store) {
    if (store->depth >= MAX_TRIPS) {
        for (int i = 0; i + 1 < store->depth; i += 1) {
            store->stack[i] = store->stack[i + 1];
        }
        store->depth -= 1;
    }
    Snapshot *snap = &store->stack[store->depth];
    snap->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        clone_trip(&store->trips[i], &snap->trips[i]);
    }
    store->depth += 1;
    return true;
}

const char *hist_undo(Store *store, int steps) {
    if (steps < 1) {
        return "UNDO";
    }
    if (steps > store->depth) {
        return "UNDO";
    }
    Snapshot snap;
    snap.count = 0;
    for (int i = 0; i < steps; i += 1) {
        snap = store->stack[store->depth - 1];
        store->depth -= 1;
    }
    store->count = snap.count;
    for (int i = 0; i < snap.count; i += 1) {
        clone_trip(&snap.trips[i], &store->trips[i]);
    }
    return NULL;
}
