#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->capacity = MAX_RECORDS;
}

void store_reset(Store *store) {
    store->count = 0;
}

int store_size(const Store *store) {
    return store->count;
}

Record *store_get(Store *store, int id) {
    int i;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].id == id) {
            return &store->items[i];
        }
    }
    return NULL;
}

bool store_contains(const Store *store, int id) {
    int i;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].id == id) {
            return true;
        }
    }
    return false;
}

bool store_insert(Store *store, const Record *rec) {
    if (store->count >= store->capacity) {
        return false;
    }
    int pos = 0;
    while (pos < store->count && store->items[pos].id < rec->id) {
        pos += 1;
    }
    int i;
    for (i = store->count; i > pos; i -= 1) {
        store->items[i] = store->items[i - 1];
    }
    store->items[pos] = *rec;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, int id) {
    int pos = -1;
    int i;
    for (i = 0; i < store->count; i += 1) {
        if (store->items[i].id == id) {
            pos = i;
            break;
        }
    }
    if (pos < 0) {
        return false;
    }
    for (i = pos; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return true;
}

int store_all(const Store *store, Record *out, int cap) {
    int written = 0;
    int i;
    for (i = 0; i < store->count && written < cap; i += 1) {
        out[written] = store->items[i];
        written += 1;
    }
    return written;
}

int store_by_sport(const Store *store, const char *sport, Record *out, int cap) {
    int written = 0;
    int i;
    for (i = 0; i < store->count && written < cap; i += 1) {
        if (strcmp(store->items[i].sport, sport) == 0) {
            out[written] = store->items[i];
            written += 1;
        }
    }
    return written;
}
