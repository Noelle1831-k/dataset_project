#include "app.hpp"

using namespace std;

const size_t MAX_HISTORY = 64;

void history_record(History &history, const Catalog &catalog) {
    history.snapshots.push_back(clone_catalog(catalog));
    while (history.snapshots.size() > MAX_HISTORY) {
        history.snapshots.erase(history.snapshots.begin());
    }
}

bool history_undo(History &history, Catalog &restored) {
    if (history.snapshots.empty()) {
        return false;
    }
    restored = history.snapshots.back();
    history.snapshots.pop_back();
    return true;
}

int history_depth(const History &history) {
    return static_cast<int>(history.snapshots.size());
}
