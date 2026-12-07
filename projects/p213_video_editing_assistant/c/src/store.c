#include "app.h"

void store_init(Store *store) {
    store->capacity = STORE_CAPACITY;
    store->count = 0;
    store->items = (Item **)calloc(store->capacity, sizeof(Item *));
    if (store->items == NULL) {
        store->capacity = 0;
    }
}

void store_free(Store *store) {
    size_t i = 0;
    while (i < store->count) {
        free(store->items[i]);
        i += 1;
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

Item make_item(const char *id, int duration_ms, int quality, int cuts) {
    Item item;
    snprintf(item.id, sizeof(item.id), "%s", id);
    item.duration_ms = duration_ms;
    item.quality = quality;
    item.cuts = cuts;
    item.cut_ms = 0;
    item.transition_ms = 500;
    item.boost = 0;
    item.edits = 0;
    return item;
}

int store_insert(Store *store, const Item *item) {
    if (store->count >= store->capacity) {
        return 0;
    }
    Item *copy = (Item *)malloc(sizeof(Item));
    if (copy == NULL) {
        return 0;
    }
    *copy = *item;
    store->items[store->count] = copy;
    store->count += 1;
    return 1;
}

int store_contains(const Store *store, const char *id) {
    size_t i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i]->id, id) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

Item *store_find(Store *store, const char *id) {
    size_t i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i]->id, id) == 0) {
            return store->items[i];
        }
        i += 1;
    }
    return NULL;
}

int store_replace(Store *store, const Item *item) {
    Item *existing = store_find(store, item->id);
    if (existing != NULL) {
        *existing = *item;
        return 1;
    }
    return store_insert(store, item);
}

int store_remove(Store *store, const char *id) {
    size_t i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i]->id, id) == 0) {
            free(store->items[i]);
            size_t j = i;
            while (j + 1 < store->count) {
                store->items[j] = store->items[j + 1];
                j += 1;
            }
            store->count -= 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
