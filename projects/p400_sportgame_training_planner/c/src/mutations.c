#include "app.h"

void add_item(Store *store, History *history, const char *name, int sets, int reps, int load) {
    Item probe;
    probe.item_id = 0;
    probe.sets = sets;
    probe.reps = reps;
    probe.load = load;
    if (store_used_cost(store) + item_cost(&probe) > store->capacity) {
        print_err(ERR_CAPACITY);
        return;
    }
    Item item;
    item.item_id = store->next_id;
    snprintf(item.name, sizeof(item.name), "%s", name);
    item.sets = sets;
    item.reps = reps;
    item.load = load;
    store->next_id = store->next_id + 1;
    store->items[store->count] = item;
    store->count += 1;
    history_record(history, ADD_KIND, item.item_id, name, sets, reps, load);
    printf("OK ADD %d\n", item.item_id);
}

void update_item(Store *store, History *history, int item_id, int sets, int reps, int load) {
    int pos = store_index_of(store, item_id);
    if (pos < 0) {
        print_err(ERR_NOTFOUND);
        return;
    }
    Item probe;
    probe.item_id = 0;
    probe.sets = sets;
    probe.reps = reps;
    probe.load = load;
    Item *item = &store->items[pos];
    int projected = store_used_cost(store) - item_cost(item) + item_cost(&probe);
    if (projected > store->capacity) {
        print_err(ERR_CAPACITY);
        return;
    }
    history_record(history, UPDATE_KIND, item_id, item->name, item->sets, item->reps, item->load);
    item->sets = sets;
    item->reps = reps;
    item->load = load;
    printf("OK UPDATE %d\n", item_id);
}

void delete_item(Store *store, History *history, int item_id) {
    int pos = store_index_of(store, item_id);
    if (pos < 0) {
        print_err(ERR_NOTFOUND);
        return;
    }
    Item removed = store_remove_at(store, pos);
    history_record(history, DEL_KIND, removed.item_id, removed.name, removed.sets, removed.reps, removed.load);
    printf("OK DEL %d\n", item_id);
}
