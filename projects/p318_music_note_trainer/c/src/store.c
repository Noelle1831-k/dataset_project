#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_add(Store *store, const Exercise *item) {
    if (store_get(store, item->id) != NULL) {
        return 0;
    }
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return 1;
}

Exercise *store_get(Store *store, int id) {
    int index = 0;
    while (index < store->count) {
        if (store->items[index].id == id) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

int store_remove(Store *store, int id) {
    int index = 0;
    while (index < store->count) {
        if (store->items[index].id == id) {
            int move = index;
            while (move + 1 < store->count) {
                store->items[move] = store->items[move + 1];
                move += 1;
            }
            store->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_size(const Store *store) {
    return store->count;
}
