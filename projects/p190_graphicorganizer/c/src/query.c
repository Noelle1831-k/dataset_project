#include "app.h"

int filter_layer(const Item *items, int count, long long layer, Item *out, int capacity) {
    if (layer < 0) {
        int index = 0;
        while (index < count && index < capacity) {
            out[index] = items[index];
            index += 1;
        }
        return index;
    }
    int selected = 0;
    int index = 0;
    while (index < count) {
        if (items[index].layer == layer && selected < capacity) {
            out[selected] = items[index];
            selected += 1;
        }
        index += 1;
    }
    return selected;
}

int list_items(const Store *store, long long layer, Item *out, int capacity) {
    Item sorted[MAX_ITEMS];
    int count = store_ordered(store, sorted, MAX_ITEMS);
    return filter_layer(sorted, count, layer, out, capacity);
}

int count_layer(const Store *store, long long layer) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        if (store->items[index].layer == layer) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

int contains_label(const Store *store, const char *label) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].label, label) == 0) {
            return 1;
        }
        index += 1;
    }
    return 0;
}
