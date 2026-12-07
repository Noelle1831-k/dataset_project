/* Fixed-capacity active vehicle registry with deterministic ordering. */

#include "app.h"

static int compare_by_id(const void *left, const void *right)
{
    const Vehicle *a = (const Vehicle *)left;
    const Vehicle *b = (const Vehicle *)right;
    return strcmp(a->id, b->id);
}

void store_init(Store *store)
{
    int index = 0;
    store->count = 0;
    for (index = 0; index < MAX_VEHICLES; index++) {
        store->items[index].capacity = 0;
        store->items[index].x = 0;
        store->items[index].y = 0;
        store->items[index].fare = 0;
        store->items[index].id[0] = '\0';
    }
}

int store_count(const Store *store)
{
    return store->count;
}

bool store_full(const Store *store)
{
    return store->count >= MAX_VEHICLES;
}

Vehicle *store_get(Store *store, const char *identifier)
{
    int index = 0;
    for (index = 0; index < store->count; index++) {
        if (strcmp(store->items[index].id, identifier) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Vehicle *vehicle)
{
    if (store->count >= MAX_VEHICLES) {
        return false;
    }
    if (store_get(store, vehicle->id) != NULL) {
        return false;
    }
    store->items[store->count] = *vehicle;
    store->count++;
    return true;
}

bool store_replace(Store *store, const Vehicle *vehicle)
{
    Vehicle *slot = store_get(store, vehicle->id);
    if (slot == NULL) {
        return false;
    }
    *slot = *vehicle;
    return true;
}

bool store_remove(Store *store, const char *identifier, Vehicle *out)
{
    int index = 0;
    for (index = 0; index < store->count; index++) {
        if (strcmp(store->items[index].id, identifier) != 0) {
            continue;
        }
        *out = store->items[index];
        store->items[index] = store->items[store->count - 1];
        store->count--;
        return true;
    }
    return false;
}

void store_sorted(const Store *store, Vehicle *out, int *out_count)
{
    int index = 0;
    for (index = 0; index < store->count; index++) {
        out[index] = store->items[index];
    }
    *out_count = store->count;
    qsort(out, (size_t)store->count, sizeof(Vehicle), compare_by_id);
}
