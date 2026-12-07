#include "app.hpp"

using namespace std;

int History::size() const {
    return static_cast<int>(items.size());
}

void History::record(const Store &store, const string &action) {
    if (size() >= MAX_HISTORY) {
        items.erase(items.begin());
    }
    Snapshot snapshot;
    snapshot.action = action;
    snapshot.state = store.clone();
    items.push_back(snapshot);
}

bool History::discard_last() {
    if (items.empty()) {
        return false;
    }
    items.pop_back();
    return true;
}

string History::undo(Store &store) {
    if (items.empty()) {
        return "";
    }
    Snapshot snapshot = items.back();
    items.pop_back();
    store.replace_with(snapshot.state);
    return snapshot.action;
}

void History::clear() {
    items.clear();
}

string History::last_action() const {
    return items.empty() ? "-" : items.back().action;
}
