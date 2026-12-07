#include "app.hpp"

using namespace std;

History new_history() {
    History history;
    return history;
}

void history_push(History &history, const Store &store) {
    if (history.snaps.size() >= 64) {
        history.snaps.erase(history.snaps.begin());
    }
    history.snaps.push_back(clone_filters(store));
}

int history_count(const History &history) {
    return static_cast<int>(history.snaps.size());
}

int history_undo(History &history, Store &store) {
    if (history.snaps.empty()) {
        return -1;
    }
    vector<Filter> snapshot = history.snaps.back();
    history.snaps.pop_back();
    store.items.clear();
    store.items = snapshot;
    return static_cast<int>(history.snaps.size());
}
