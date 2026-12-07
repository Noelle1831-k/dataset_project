#include "app.hpp"

Snapshot capture(const Store &store) {
    Snapshot snapshot;
    snapshot.palettes = store.palettes;
    return snapshot;
}

void history_record(Store &store) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    store.history.push_back(capture(store));
}

bool history_restore(Store &store) {
    if (store.history.empty()) {
        return false;
    }
    Snapshot snapshot = store.history.back();
    store.history.pop_back();
    store.palettes = snapshot.palettes;
    return true;
}
