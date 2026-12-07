#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
    store->limit = DEFAULT_CAPACITY;
    store->order = 0;
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

static int store_grow(Store *store) {
    int next = store->cap == 0 ? 8 : store->cap * 2;
    Record *grown = (Record *)realloc(store->items, sizeof(Record) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->cap = next;
    return 1;
}

int store_count(const Store *store) {
    return store->count;
}

int store_find(const Store *store, const char *fid) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, fid) == 0) {
            return i;
        }
    }
    return -1;
}

int store_is_full(const Store *store) {
    return (long long)store->count >= store->limit;
}

static int store_place(Store *store, const char *fid, long long size,
                       const char *path) {
    if (store->count >= store->cap && !store_grow(store)) {
        return 0;
    }
    Record *slot = &store->items[store->count];
    memcpy(slot->id, fid, strlen(fid) + 1);
    slot->size = size;
    memcpy(slot->path, path, strlen(path) + 1);
    extract_ext(path, slot->ext);
    store->order += 1;
    slot->seq = store->order;
    store->count += 1;
    return 1;
}

int store_insert(Store *store, const char *fid, long long size, const char *path) {
    if (store_find(store, fid) >= 0) {
        return 0;
    }
    if (store_is_full(store)) {
        return 0;
    }
    return store_place(store, fid, size, path);
}

int store_restore(Store *store, const char *fid, long long size, const char *path) {
    if (store_find(store, fid) >= 0) {
        return 0;
    }
    return store_place(store, fid, size, path);
}

int store_remove(Store *store, const char *fid, Record *removed) {
    int index = store_find(store, fid);
    if (index < 0) {
        return 0;
    }
    *removed = store->items[index];
    store->count -= 1;
    if (index < store->count) {
        store->items[index] = store->items[store->count];
    }
    return 1;
}

int store_update_size(Store *store, const char *fid, long long size,
                      long long *previous) {
    int index = store_find(store, fid);
    if (index < 0) {
        return 0;
    }
    *previous = store->items[index].size;
    store->items[index].size = size;
    return 1;
}

void store_set_capacity(Store *store, long long capacity) {
    store->limit = capacity;
}

long long store_total(const Store *store) {
    long long total = 0;
    for (int i = 0; i < store->count; i += 1) {
        total += store->items[i].size;
    }
    return total;
}
