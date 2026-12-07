#include "app.hpp"

void record_action(Store &store, const std::string &kind, const std::string &ident,
                   int cost, int quality, int runs, int last, int field) {
    if (store.history.size() >= 4096) {
        store.history.erase(store.history.begin());
    }
    Action action{kind, ident, cost, quality, runs, last, field};
    store.history.push_back(action);
}

std::string undo_last(Store &store) {
    if (store.history.empty()) {
        return "ERR EMPTY";
    }
    Action action = store.history.back();
    store.history.pop_back();
    Item *item = find_item(store, action.id);
    if (action.kind == "ADD") {
        if (item == nullptr) {
            return "ERR NOTFOUND";
        }
        remove_item(store, action.id);
    } else if (action.kind == "DEL") {
        if (item != nullptr) {
            return "ERR EXISTS";
        }
        add_item(store, Item{action.id, action.field, action.cost,
                             action.quality, action.runs, action.last});
    } else if (action.kind == "SET") {
        if (item == nullptr) {
            return "ERR NOTFOUND";
        }
        item->cost = action.cost;
        item->quality = action.quality;
    } else if (action.kind == "RUN") {
        if (item == nullptr) {
            return "ERR NOTFOUND";
        }
        item->runs = action.runs;
        item->last = action.last;
    }
    return "UNDO " + action.kind + " " + action.id;
}
