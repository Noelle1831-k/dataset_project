#include "app.h"

void store_init(Store *store)
{
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store)
{
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

Photo *store_find(Store *store, const char *pid)
{
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].pid, pid) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

static int store_reserve(Store *store, int wanted)
{
    if (wanted <= store->capacity) {
        return 1;
    }
    int next = store->capacity == 0 ? 8 : store->capacity;
    while (next < wanted) {
        next *= 2;
    }
    Photo *grown = (Photo *)realloc(store->items, sizeof(Photo) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->capacity = next;
    return 1;
}

int store_add(Store *store, const Photo *photo)
{
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    store->items[store->count] = *photo;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *pid)
{
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].pid, pid) == 0) {
            for (int j = i; j + 1 < store->count; j += 1) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_palette_count(const Store *store)
{
    int done = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (store->items[i].has_palette) {
            done += 1;
        }
    }
    return done;
}

Photo *store_clone(const Store *store, int *count_out)
{
    Photo *copy = NULL;
    *count_out = store->count;
    if (store->count <= 0) {
        return NULL;
    }
    copy = (Photo *)malloc(sizeof(Photo) * (size_t)store->count);
    if (copy == NULL) {
        *count_out = 0;
        return NULL;
    }
    memcpy(copy, store->items, sizeof(Photo) * (size_t)store->count);
    return copy;
}

void store_assign(Store *store, const Photo *items, int count)
{
    if (count <= 0) {
        store->count = 0;
        return;
    }
    if (!store_reserve(store, count)) {
        store->count = 0;
        return;
    }
    memcpy(store->items, items, sizeof(Photo) * (size_t)count);
    store->count = count;
}
