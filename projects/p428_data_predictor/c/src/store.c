#include "app.h"

static bool store_grow(Store *store) {
    if (store->len < store->cap) {
        return true;
    }
    if (store->cap >= APP_CAPACITY) {
        return false;
    }
    int next = store->cap == 0 ? 16 : store->cap * 2;
    if (next > APP_CAPACITY) {
        next = APP_CAPACITY;
    }
    Row *grown = (Row *)realloc(store->rows, sizeof(Row) * (size_t)next);
    if (grown == NULL) {
        return false;
    }
    store->rows = grown;
    store->cap = next;
    return true;
}

bool store_init(Store *store) {
    store->rows = (Row *)malloc(sizeof(Row) * 16);
    store->len = 0;
    store->cap = 16;
    return store->rows != NULL;
}

void store_free(Store *store) {
    free(store->rows);
    store->rows = NULL;
    store->len = 0;
    store->cap = 0;
}

int store_size(const Store *store) {
    return store->len;
}

Row *store_find(Store *store, int record_id) {
    for (int pos = 0; pos < store->len; ++pos) {
        if (store->rows[pos].id == record_id) {
            return &store->rows[pos];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Row *row) {
    if (store_find(store, row->id) != NULL) {
        return false;
    }
    if (!store_grow(store)) {
        return false;
    }
    store->rows[store->len] = *row;
    store->len += 1;
    return true;
}

bool store_replace(Store *store, const Row *row) {
    Row *existing = store_find(store, row->id);
    if (existing == NULL) {
        return false;
    }
    *existing = *row;
    return true;
}

bool store_remove(Store *store, int record_id) {
    for (int pos = 0; pos < store->len; ++pos) {
        if (store->rows[pos].id != record_id) {
            continue;
        }
        for (int move = pos; move + 1 < store->len; ++move) {
            store->rows[move] = store->rows[move + 1];
        }
        store->len -= 1;
        return true;
    }
    return false;
}
