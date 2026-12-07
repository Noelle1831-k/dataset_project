#include "app.hpp"

using namespace std;

void history_init(History &history) {
    history.items.clear();
}

void history_record(History &history, const string &action,
                    const string &name, const Profile *before) {
    Snapshot snapshot;
    snapshot.action = action;
    snapshot.name = name;
    snapshot.has_before = before != nullptr;
    if (before != nullptr) {
        snapshot.before = *before;
    }
    history.items.push_back(snapshot);
    if (static_cast<int>(history.items.size()) > MAX_HISTORY) {
        history.items.erase(history.items.begin());
    }
}

bool history_undo(History &history, Store &store, Snapshot &result) {
    if (history.items.empty()) {
        return false;
    }
    result = history.items.back();
    history.items.pop_back();
    if (result.has_before) {
        store_upsert(store, result.before);
    } else {
        store_remove(store, result.name);
    }
    return true;
}
