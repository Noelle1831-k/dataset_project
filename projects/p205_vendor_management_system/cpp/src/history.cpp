#include "app.hpp"

void history_record(History &history, const Store &store) {
    history.frames.push_back(store_clone(store));
    if (static_cast<int>(history.frames.size()) > MAX_HISTORY) {
        history.frames.erase(history.frames.begin());
    }
}

bool history_undo(History &history, Store &store) {
    if (history.frames.empty()) {
        return false;
    }
    std::vector<Vendor> items = history.frames.back();
    history.frames.pop_back();
    store_load(store, items);
    return true;
}

int history_depth(const History &history) {
    return static_cast<int>(history.frames.size());
}

void history_clear(History &history) {
    history.frames.clear();
}
