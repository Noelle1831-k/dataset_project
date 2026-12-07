#include "app.h"

void store_init(Store *store, int capacity) {
    store->count = 0;
    store->capacity = capacity;
    store->seq = 0;
}

int store_count(const Store *store) {
    return store->count;
}

Ticket *store_find(Store *store, const char *tid) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].tid, tid) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

int store_add(Store *store, const Ticket *item) {
    if (store->count >= store->capacity) {
        return 0;
    }
    store->items[store->count] = *item;
    store->count += 1;
    store->seq += 1;
    return 1;
}

int store_remove_state(Store *store, const char *state) {
    int read = 0;
    int write = 0;
    int removed = 0;
    while (read < store->count) {
        if (strcmp(store->items[read].state, state) == 0) {
            removed += 1;
        } else {
            store->items[write] = store->items[read];
            write += 1;
        }
        read += 1;
    }
    store->count = write;
    return removed;
}

int store_snapshot(const Store *store, Ticket *snapshot) {
    int index = 0;
    while (index < store->count) {
        snapshot[index] = store->items[index];
        index += 1;
    }
    return store->count;
}

void store_restore(Store *store, const Ticket *snapshot, int count) {
    int index = 0;
    while (index < count) {
        store->items[index] = snapshot[index];
        index += 1;
    }
    store->count = count;
}
