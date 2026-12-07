#include "app.h"

void store_init(Store *store, long long budget) {
    store->tick = 0;
    store->budget = budget;
    store->count = 0;
}

int store_index(const Store *store, const char *uid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->units[i].uid, uid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int store_add(Store *store, const Unit *unit) {
    if (store->count >= MAX_UNITS) {
        return 0;
    }
    int pos = store->count;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->units[i].uid, unit->uid) > 0) {
            pos = i;
            break;
        }
        i += 1;
    }
    int j = store->count;
    while (j > pos) {
        store->units[j] = store->units[j - 1];
        j -= 1;
    }
    store->units[pos] = *unit;
    store->count += 1;
    return 1;
}

Unit *store_get(Store *store, const char *uid) {
    int idx = store_index(store, uid);
    if (idx < 0) {
        return NULL;
    }
    return &store->units[idx];
}

int store_remove(Store *store, const char *uid) {
    int idx = store_index(store, uid);
    if (idx < 0) {
        return 0;
    }
    int j = idx;
    while (j + 1 < store->count) {
        store->units[j] = store->units[j + 1];
        j += 1;
    }
    store->count -= 1;
    return 1;
}

long long store_count_status(const Store *store, const char *status) {
    long long total = 0;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->units[i].status, status) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

Snapshot snapshot_take(const Store *store) {
    Snapshot snap;
    snap.tick = store->tick;
    snap.budget = store->budget;
    snap.count = store->count;
    int cap = store->count > 0 ? store->count : 1;
    snap.units = (Unit *)malloc(sizeof(Unit) * (size_t)cap);
    if (snap.units == NULL) {
        snap.count = 0;
        return snap;
    }
    int i = 0;
    while (i < store->count) {
        snap.units[i] = store->units[i];
        i += 1;
    }
    return snap;
}

void snapshot_free(Snapshot *snap) {
    if (snap->units != NULL) {
        free(snap->units);
        snap->units = NULL;
    }
}

void store_restore(Store *store, const Snapshot *snap) {
    store->tick = snap->tick;
    store->budget = snap->budget;
    int limit = snap->count;
    if (limit > MAX_UNITS) {
        limit = MAX_UNITS;
    }
    store->count = limit;
    int i = 0;
    while (i < limit) {
        store->units[i] = snap->units[i];
        i += 1;
    }
}
