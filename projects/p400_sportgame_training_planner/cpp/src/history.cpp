#include "app.hpp"

Action::Action() : kind(0), item_id(0), name(""), sets(0), reps(0), load(0) {
}

Action::Action(int k, int id, const string &label, int s, int r, int l)
    : kind(k), item_id(id), name(label), sets(s), reps(r), load(l) {
}

void History::clear() {
    entries.clear();
}

void History::record(int kind, int id, const string &label, int s, int r, int l) {
    entries.push_back(Action(kind, id, label, s, r, l));
    while ((int)entries.size() > MAX_DEPTH) {
        entries.erase(entries.begin());
    }
}

string History::undo(Store &store) {
    if (entries.empty()) {
        return ERR_NO_UNDO;
    }
    Action action = entries.back();
    entries.pop_back();
    char buffer[64];
    if (action.kind == ADD_KIND) {
        int pos = store.index_of(action.item_id);
        if (pos < 0) {
            return ERR_NOTFOUND;
        }
        store.remove_at(pos);
        snprintf(buffer, sizeof(buffer), "OK UNDO ADD %d", action.item_id);
        return string(buffer);
    }
    if (action.kind == UPDATE_KIND) {
        int pos = store.index_of(action.item_id);
        if (pos < 0) {
            return ERR_NOTFOUND;
        }
        Item &item = store.items[pos];
        item.sets = action.sets;
        item.reps = action.reps;
        item.load = action.load;
        snprintf(buffer, sizeof(buffer), "OK UNDO UPDATE %d", action.item_id);
        return string(buffer);
    }
    Item restored(action.item_id, action.name, action.sets, action.reps, action.load);
    store.insert_item(restored);
    snprintf(buffer, sizeof(buffer), "OK UNDO DEL %d", action.item_id);
    return string(buffer);
}
