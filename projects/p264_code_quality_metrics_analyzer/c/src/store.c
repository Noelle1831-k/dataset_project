#include "app.h"

int store_all(const Store *store, const Item *out[], int max) {
    int index = 0;
    while (index < store->count && index < max) {
        out[index] = &store->items[index];
        index += 1;
    }
    return index;
}

void store_init(Store *store) {
    store->count = 0;
}

bool store_has(const Store *store, const char *ident) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            return true;
        }
        index += 1;
    }
    return false;
}

bool store_full(const Store *store) {
    return store->count >= MAX_MODULES;
}

Item *store_get(Store *store, const char *ident) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

const Item *store_find(const Store *store, const char *ident) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

bool store_insert(Store *store, const Item *item) {
    if (store_full(store) || store_has(store, item->ident)) {
        return false;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return true;
}

bool store_erase(Store *store, const char *ident, Item *out) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].ident, ident) == 0) {
            *out = store->items[index];
            int cursor = index;
            while (cursor + 1 < store->count) {
                store->items[cursor] = store->items[cursor + 1];
                cursor += 1;
            }
            store->count -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}
