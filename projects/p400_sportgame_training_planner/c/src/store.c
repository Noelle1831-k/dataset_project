#include "app.h"

int item_volume(const Item *item) {
    return item->sets * item->reps;
}

int item_tonnage(const Item *item) {
    return item->sets * item->reps * item->load;
}

int item_cost(const Item *item) {
    return (item->sets * item->reps * (50 + item->load)) / 100;
}

void store_init(Store *store) {
    store->ready = false;
    snprintf(store->athlete, sizeof(store->athlete), "%s", "");
    snprintf(store->sport, sizeof(store->sport), "%s", "");
    store->capacity = 0;
    store->next_id = 1;
    store->count = 0;
}

void store_reset(Store *store, const char *athlete, const char *sport, int capacity) {
    store->ready = true;
    snprintf(store->athlete, sizeof(store->athlete), "%s", athlete);
    snprintf(store->sport, sizeof(store->sport), "%s", sport);
    store->capacity = capacity;
    store->next_id = 1;
    store->count = 0;
}

int store_index_of(const Store *store, int item_id) {
    int pos = 0;
    while (pos < store->count) {
        if (store->items[pos].item_id == item_id) {
            return pos;
        }
        pos += 1;
    }
    return -1;
}

void store_insert_item(Store *store, const Item *item) {
    int pos = 0;
    while (pos < store->count && store->items[pos].item_id < item->item_id) {
        pos += 1;
    }
    int index = store->count;
    while (index > pos) {
        store->items[index] = store->items[index - 1];
        index -= 1;
    }
    store->items[pos] = *item;
    store->count += 1;
    if (item->item_id >= store->next_id) {
        store->next_id = item->item_id + 1;
    }
}

Item store_remove_at(Store *store, int pos) {
    Item removed = store->items[pos];
    int index = pos;
    while (index < store->count - 1) {
        store->items[index] = store->items[index + 1];
        index += 1;
    }
    store->count -= 1;
    return removed;
}

int store_used_cost(const Store *store) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        total += item_cost(&store->items[index]);
        index += 1;
    }
    return total;
}
