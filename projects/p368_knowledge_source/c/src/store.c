#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->capacity = MAX_ITEMS;
}

int store_count(const Store *store) {
    return store->count;
}

Item *store_find(Store *store, const char *ident) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

bool store_exists(const Store *store, const char *ident) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

bool store_insert(Store *store, const Item *item) {
    if (store->count >= store->capacity) {
        return false;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *ident) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            for (int move = index; move + 1 < store->count; move += 1) {
                store->items[move] = store->items[move + 1];
            }
            store->count -= 1;
            return true;
        }
    }
    return false;
}

int store_collect(Store *store, Item **out, int maximum) {
    int count = 0;
    for (int index = 0; index < store->count && count < maximum; index += 1) {
        out[count] = &store->items[index];
        count += 1;
    }
    return count;
}
