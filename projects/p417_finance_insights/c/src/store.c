#include "app.h"

void store_init(LedgerStore *store) {
    store->count = 0;
}

int store_find(const LedgerStore *store, int ident) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (store->items[index].id == ident) {
            return index;
        }
    }
    return -1;
}

bool store_insert(LedgerStore *store, const Tx *item) {
    if (store_find(store, item->id) >= 0 || store->count >= MAX_ITEMS) {
        return false;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return true;
}

bool store_replace(LedgerStore *store, const Tx *item) {
    int index = store_find(store, item->id);
    if (index < 0) {
        return false;
    }
    store->items[index] = *item;
    return true;
}

bool store_remove(LedgerStore *store, int ident, Tx *removed) {
    int index = store_find(store, ident);
    int cursor;
    if (index < 0) {
        return false;
    }
    *removed = store->items[index];
    for (cursor = index; cursor < store->count - 1; cursor += 1) {
        store->items[cursor] = store->items[cursor + 1];
    }
    store->count -= 1;
    return true;
}

void store_restore(LedgerStore *store, const Tx *item) {
    int index = store_find(store, item->id);
    if (index >= 0) {
        store->items[index] = *item;
    } else if (store->count < MAX_ITEMS) {
        store->items[store->count] = *item;
        store->count += 1;
    }
}

int store_count(const LedgerStore *store) {
    return store->count;
}
