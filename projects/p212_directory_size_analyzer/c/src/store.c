#include "app.h"

bool store_has(const Store *store, long long id) {
    int index = 0;
    while (index < store->count) {
        if (store->records[index].id == id) {
            return true;
        }
        index += 1;
    }
    return false;
}

const Dir *store_find_const(const Store *store, long long id) {
    int index = 0;
    while (index < store->count) {
        if (store->records[index].id == id) {
            return &store->records[index];
        }
        index += 1;
    }
    return NULL;
}

Dir *store_find(Store *store, long long id) {
    int index = 0;
    while (index < store->count) {
        if (store->records[index].id == id) {
            return &store->records[index];
        }
        index += 1;
    }
    return NULL;
}

bool store_is_full(const Store *store) {
    return store->count >= MAX_DIRS;
}

bool store_insert(Store *store, const Dir *record) {
    if (store->count >= MAX_DIRS) {
        return false;
    }
    store->records[store->count] = *record;
    store->count += 1;
    return true;
}

bool store_drop(Store *store, long long id) {
    int index = 0;
    while (index < store->count) {
        if (store->records[index].id == id) {
            int move = index;
            while (move < store->count - 1) {
                store->records[move] = store->records[move + 1];
                move += 1;
            }
            store->count -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}

int store_snapshot(const Store *store, Dir *out) {
    int index = 0;
    while (index < store->count) {
        out[index] = store->records[index];
        index += 1;
    }
    return store->count;
}

int store_owner_index(const Store *store, const char *owner, Dir *out) {
    int chosen = 0;
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->records[index].owner, owner) == 0) {
            out[chosen] = store->records[index];
            chosen += 1;
        }
        index += 1;
    }
    return chosen;
}
