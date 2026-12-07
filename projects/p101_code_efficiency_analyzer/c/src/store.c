#include "app.h"

void store_init(Store *store)
{
    store->count = 0;
}

int store_count(const Store *store)
{
    return store->count;
}

int store_find_index(const Store *store, const char *rid)
{
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].rid, rid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Record *store_find(Store *store, const char *rid)
{
    int index = store_find_index(store, rid);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_insert(Store *store, const Record *record)
{
    if (store->count >= MAX_RECORDS) {
        return false;
    }
    if (store_find_index(store, record->rid) >= 0) {
        return false;
    }
    store->items[store->count] = *record;
    store->count += 1;
    return true;
}

bool store_remove_at(Store *store, int index, Record *out)
{
    if (index < 0 || index >= store->count) {
        return false;
    }
    *out = store->items[index];
    for (int i = index; i + 1 < store->count; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return true;
}

bool store_restore(Store *store, const Record *record)
{
    if (store->count >= MAX_RECORDS) {
        return false;
    }
    if (store_find_index(store, record->rid) >= 0) {
        return false;
    }
    store->items[store->count] = *record;
    store->count += 1;
    return true;
}

int store_ordered_indices(const Store *store, int *indices)
{
    int total = store->count;
    for (int i = 0; i < total; i += 1) {
        indices[i] = i;
    }
    int i = 1;
    while (i < total) {
        int slot = indices[i];
        int j = i - 1;
        while (j >= 0 && strcmp(store->items[indices[j]].rid,
                                 store->items[slot].rid) > 0) {
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = slot;
        i += 1;
    }
    return total;
}
