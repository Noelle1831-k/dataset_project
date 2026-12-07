#include "app.h"

static int compare_items(const void *left, const void *right) {
    const Item *first = (const Item *)left;
    const Item *second = (const Item *)right;
    if (first->layer != second->layer) {
        return first->layer < second->layer ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

static int find_item(const Store *store, const char *ident) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, ident) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int store_has(const Store *store, const char *ident) {
    return find_item(store, ident) >= 0;
}

Item *store_get(Store *store, const char *ident) {
    int index = find_item(store, ident);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

int store_put(Store *store, const Item *item) {
    int index = find_item(store, item->id);
    if (index >= 0) {
        store->items[index] = *item;
        return 1;
    }
    if (store->count >= MAX_ITEMS) {
        return 0;
    }
    store->items[store->count] = *item;
    store->count += 1;
    return 1;
}

void store_remove(Store *store, const char *ident) {
    int index = find_item(store, ident);
    if (index < 0) {
        return;
    }
    int cursor = index;
    while (cursor + 1 < store->count) {
        store->items[cursor] = store->items[cursor + 1];
        cursor += 1;
    }
    store->count -= 1;
}

int store_count(const Store *store) {
    return store->count;
}

int store_ordered(const Store *store, Item *out, int capacity) {
    int count = store->count;
    if (count > capacity) {
        count = capacity;
    }
    int index = 0;
    while (index < count) {
        out[index] = store->items[index];
        index += 1;
    }
    qsort(out, (size_t)count, sizeof(Item), compare_items);
    return count;
}

int store_layers(const Store *store, long long *layers, long long *counts, int capacity) {
    int result_count = 0;
    long long layer = 0;
    while (layer <= 999) {
        long long found = 0;
        int index = 0;
        while (index < store->count) {
            if (store->items[index].layer == layer) {
                found += 1;
            }
            index += 1;
        }
        if (found > 0 && result_count < capacity) {
            layers[result_count] = layer;
            counts[result_count] = found;
            result_count += 1;
        }
        layer += 1;
    }
    return result_count;
}
