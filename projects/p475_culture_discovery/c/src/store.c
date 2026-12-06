#include "app.h"

Store *new_store(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    return store;
}

void free_store(Store *store) {
    free(store);
}

Entry *store_get(Store *store, const char *id) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
        i += 1;
    }
    return NULL;
}

bool store_exists(const Store *store, const char *id) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}

int store_count(const Store *store) {
    return store->count;
}

bool store_full(const Store *store) {
    return store->count >= MAX_ENTRIES;
}

bool store_insert(Store *store, const Entry *entry) {
    if (store_full(store)) {
        return false;
    }
    store->items[store->count] = *entry;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *id, Entry *removed) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, id) == 0) {
            *removed = store->items[i];
            while (i + 1 < store->count) {
                store->items[i] = store->items[i + 1];
                i += 1;
            }
            store->count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

int store_snapshot(const Store *store, Entry *out, int capacity) {
    int limit = store->count;
    int i = 0;
    if (limit > capacity) {
        limit = capacity;
    }
    while (i < limit) {
        out[i] = store->items[i];
        i += 1;
    }
    return limit;
}

int distinct_regions(const Entry *entries, int count) {
    int distinct = 0;
    int i = 0;
    while (i < count) {
        int j = 0;
        bool seen = false;
        while (j < i) {
            if (strcmp(entries[j].region, entries[i].region) == 0) {
                seen = true;
                break;
            }
            j += 1;
        }
        if (!seen) {
            distinct += 1;
        }
        i += 1;
    }
    return distinct;
}
