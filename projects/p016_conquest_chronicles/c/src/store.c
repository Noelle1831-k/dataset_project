#include "app.h"

void store_init(Store *store, int gold, int food) {
    store->gold = gold;
    store->food = food;
    store->count = 0;
    store->hist_count = 0;
}

Territory *store_find(Store *store, int id) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index].id == id) {
            return &store->items[index];
        }
    }
    return NULL;
}

int store_add(Store *store, int id, const char *name, int terrain, int power, int loyalty) {
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    Territory *item = &store->items[store->count];
    item->id = id;
    strncpy(item->name, name, NAME_LEN - 1);
    item->name[NAME_LEN - 1] = '\0';
    item->terrain = terrain;
    item->power = power;
    item->loyalty = loyalty;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int id) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index].id == id) {
            for (int move = index; move < store->count - 1; move += 1) {
                store->items[move] = store->items[move + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_count(const Store *store) {
    return store->count;
}

void store_snapshot(Store *store, State *state) {
    state->gold = store->gold;
    state->food = store->food;
    state->count = store->count;
    for (int index = 0; index < store->count; index += 1) {
        state->items[index] = store->items[index];
    }
}

void store_restore(Store *store, const State *state) {
    store->gold = state->gold;
    store->food = state->food;
    store->count = state->count;
    for (int index = 0; index < state->count; index += 1) {
        store->items[index] = state->items[index];
    }
}
