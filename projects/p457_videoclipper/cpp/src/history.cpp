#include "app.hpp"

void record_add(Store &store, const std::string &clip_id) {
    HistoryEntry entry;
    entry.action = ACT_ADD;
    entry.id = clip_id;
    entry.has_item = false;
    store.history.push_back(entry);
}

void record_change(Store &store, int action, const Clip &clip) {
    HistoryEntry entry;
    entry.action = action;
    entry.id = clip.id;
    entry.has_item = true;
    entry.item = clip;
    store.history.push_back(entry);
}

bool undo(Store &store, long long steps) {
    if (steps <= 0 || static_cast<std::size_t>(steps) > store.history.size()) {
        return false;
    }
    for (long long index = 0; index < steps; index += 1) {
        HistoryEntry entry = store.history.back();
        store.history.pop_back();
        if (entry.action == ACT_ADD) {
            remove_clip(store, entry.id);
        } else if (entry.action == ACT_TRIM || entry.action == ACT_DELETE) {
            if (entry.has_item) {
                put_clip(store, entry.item);
            }
        }
    }
    return true;
}
