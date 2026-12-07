#include "app.hpp"

int item_cost(int sets, int reps, int load) {
    return (sets * reps * (50 + load)) / 100;
}

string add_item(Store &store, History &history, const string &name, int sets, int reps, int load) {
    int cost = item_cost(sets, reps, load);
    if (store.used_cost() + cost > store.capacity) {
        return ERR_CAPACITY;
    }
    Item item(store.next_id, name, sets, reps, load);
    store.next_id = store.next_id + 1;
    store.items.push_back(item);
    history.record(ADD_KIND, item.item_id, name, sets, reps, load);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK ADD %d", item.item_id);
    return string(buffer);
}

string update_item(Store &store, History &history, int id, int sets, int reps, int load) {
    int pos = store.index_of(id);
    if (pos < 0) {
        return ERR_NOTFOUND;
    }
    Item &item = store.items[pos];
    int new_cost = item_cost(sets, reps, load);
    int projected = store.used_cost() - item.cost() + new_cost;
    if (projected > store.capacity) {
        return ERR_CAPACITY;
    }
    history.record(UPDATE_KIND, id, item.name, item.sets, item.reps, item.load);
    item.sets = sets;
    item.reps = reps;
    item.load = load;
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK UPDATE %d", id);
    return string(buffer);
}

string delete_item(Store &store, History &history, int id) {
    int pos = store.index_of(id);
    if (pos < 0) {
        return ERR_NOTFOUND;
    }
    Item item = store.remove_at(pos);
    history.record(DEL_KIND, item.item_id, item.name, item.sets, item.reps, item.load);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK DEL %d", id);
    return string(buffer);
}
