#include "app.hpp"

Snapshot::Snapshot(bool had, const Skill &before) : existed(had), prev(before) {
}

int history_depth(const Store &store) {
    return (int)store.history.size();
}

void history_record(Store &store, bool existed, const Skill &prev) {
    store.history.push_back(Snapshot(existed, prev));
    while ((int)store.history.size() > MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
}

std::string history_undo(Store &store) {
    if (store.history.empty()) {
        return "ERR EMPTY";
    }
    Snapshot snap = store.history.back();
    store.history.pop_back();
    if (snap.existed) {
        int idx = store.find_index(snap.prev.sid);
        if (idx < 0) {
            store.skills.push_back(snap.prev);
        } else {
            store.skills[(std::size_t)idx] = snap.prev;
        }
    } else {
        int idx = store.find_index(snap.prev.sid);
        if (idx >= 0) {
            store.remove_at(idx);
        }
    }
    return "OK UNDO " + std::to_string(store.history.size());
}
