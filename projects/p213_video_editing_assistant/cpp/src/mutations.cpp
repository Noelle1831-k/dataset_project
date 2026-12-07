#include "app.hpp"

std::string add_clip(Store &store, History &history, const std::string &id,
                     int duration_ms, int quality, int cuts) {
    if (store_contains(store, id)) {
        return "ERR DUPLICATE";
    }
    Item item = make_item(id, duration_ms, quality, cuts);
    if (!store_insert(store, item)) {
        return "ERR CAPACITY";
    }
    history_push(history, "ADD", id, NULL);
    return "OK ADD " + id + " " + std::to_string(score_of(item));
}

std::string edit_clip(Store &store, History &history, const std::string &id,
                      int cut_ms, int transition_ms, int boost) {
    Item *item = store_find(store, id);
    if (item == NULL) {
        return "ERR NOT_FOUND";
    }
    Item previous = *item;
    item->cut_ms = cut_ms;
    item->transition_ms = transition_ms;
    item->boost = boost;
    item->edits += 1;
    history_push(history, "EDIT", id, &previous);
    return "OK EDIT " + id + " " + std::to_string(score_of(*item));
}

std::string delete_clip(Store &store, History &history, const std::string &id) {
    Item *item = store_find(store, id);
    if (item == NULL) {
        return "ERR NOT_FOUND";
    }
    Item previous = *item;
    store_remove(store, id);
    history_push(history, "DEL", id, &previous);
    return "OK DEL " + id;
}

std::string undo_clip(Store &store, History &history) {
    Snapshot snapshot;
    if (!history_pop(history, snapshot)) {
        return "ERR UNDO_EMPTY";
    }
    if (snapshot.op == "ADD") {
        store_remove(store, snapshot.id);
    } else if (snapshot.has_previous) {
        store_replace(store, snapshot.previous);
    }
    return "OK UNDO " + snapshot.op + " " + snapshot.id;
}
