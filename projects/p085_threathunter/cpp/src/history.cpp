#include "app.hpp"

namespace th {

void record(Store &store, bool restore, const Event &event) {
    if (store.hist.size() >= HISTORY_CAP) {
        store.hist.erase(store.hist.begin());
    }
    HistEntry entry;
    entry.restore = restore;
    entry.event = event;
    store.hist.push_back(entry);
}

std::size_t history_depth(Store &store) {
    return store.hist.size();
}

bool undo(Store &store, Event &reverted) {
    if (store.hist.empty()) {
        return false;
    }
    HistEntry entry = store.hist.back();
    store.hist.pop_back();
    if (!entry.restore) {
        remove_event(store, entry.event.eid);
    } else {
        Event *existing = find_event(store, entry.event.eid);
        if (existing == nullptr) {
            insert_event(store, entry.event);
        } else {
            *existing = entry.event;
        }
    }
    reverted = entry.event;
    return true;
}

void clear_history(Store &store) {
    store.hist.clear();
}

}  // namespace th
