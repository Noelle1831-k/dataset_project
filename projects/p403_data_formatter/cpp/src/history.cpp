#include "app.hpp"

using namespace std;

void History::record(const Store &store) {
    snapshots.push_back(store.snapshot());
}

bool History::canUndo() const {
    return !snapshots.empty();
}

bool History::undo(Store &store) {
    if (!canUndo()) {
        return false;
    }
    vector<Record> snapshot = snapshots.back();
    snapshots.pop_back();
    store.restore(snapshot);
    return true;
}

void History::discard() {
    if (!snapshots.empty()) {
        snapshots.pop_back();
    }
}

size_t History::depth() const {
    return snapshots.size();
}

void History::clear() {
    snapshots.clear();
}
