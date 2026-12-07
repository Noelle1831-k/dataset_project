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

Route *store_find(Store *store, const char *id)
{
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

int store_has(Store *store, const char *id)
{
    return store_find(store, id) != NULL;
}

static int grow_store(Store *store, int needed)
{
    int capacity = store->capacity;
    Route *items = NULL;
    if (needed <= capacity) {
        return 1;
    }
    while (capacity < needed) {
        capacity = capacity == 0 ? 16 : capacity * 2;
    }
    items = (Route *)realloc(store->items, sizeof(Route) * (size_t)capacity);
    if (items == NULL) {
        return 0;
    }
    store->items = items;
    store->capacity = capacity;
    return 1;
}

void store_put(Store *store, const Route *route)
{
    Route *existing = store_find(store, route->id);
    if (existing != NULL) {
        *existing = *route;
        return;
    }
    if (!grow_store(store, store->count + 1)) {
        return;
    }
    store->items[store->count] = *route;
    store->count++;
}

int store_remove(Store *store, const char *id)
{
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, id) == 0) {
            for (int j = i; j + 1 < store->count; j++) {
                store->items[j] = store->items[j + 1];
            }
            store->count--;
            return 1;
        }
    }
    return 0;
}

int store_count(Store *store)
{
    return store->count;
}

int store_sorted(Store *store, Route **out, int cap)
{
    int count = store->count;
    if (count > cap) {
        count = cap;
    }
    for (int i = 0; i < count; i++) {
        out[i] = &store->items[i];
    }
    for (int i = 1; i < count; i++) {
        Route *current = out[i];
        int cursor = i - 1;
        while (cursor >= 0 && strcmp(out[cursor]->id, current->id) > 0) {
            out[cursor + 1] = out[cursor];
            cursor--;
        }
        out[cursor + 1] = current;
    }
    return count;
}
