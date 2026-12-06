#include "app.h"

int routine_score(const Routine *item) {
    return item->priority * 1000 + item->energy * 10 + item->ok * 25 - item->skip * 15;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_find(Store *store, const char *rid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].rid, rid) == 0) {
            return i;
        }
    }
    return -1;
}

int store_get(Store *store, const char *raw, Error *err) {
    char rid[17];
    if (!parse_id(raw, rid, err)) {
        return -1;
    }
    int index = store_find(store, rid);
    if (index < 0) {
        set_error(err, "ERR MISS");
        return -1;
    }
    return index;
}

int store_insert(Store *store, const Routine *item, Error *err) {
    if (store->count >= MAX_ROUTINES) {
        return set_error(err, "ERR RANGE");
    }
    int pos = 0;
    while (pos < store->count && strcmp(store->items[pos].rid, item->rid) < 0) {
        pos += 1;
    }
    for (int i = store->count; i > pos; i -= 1) {
        store->items[i] = store->items[i - 1];
    }
    store->items[pos] = *item;
    store->count += 1;
    return 1;
}

void store_remove(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return;
    }
    for (int i = index; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
}

int store_snapshot(Store *store, Snapshot *snap) {
    snap->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        snap->items[i] = store->items[i];
    }
    return 1;
}

void store_restore(Store *store, const Snapshot *snap) {
    store->count = snap->count;
    for (int i = 0; i < snap->count; i += 1) {
        store->items[i] = snap->items[i];
    }
}
