#include "app.hpp"

using namespace std;

void prune(Store &store) {
    int overflow = static_cast<int>(store.history.size()) - MAX_HISTORY;
    while (overflow > 0) {
        store.history.erase(store.history.begin());
        overflow -= 1;
    }
}

void push(Store &store) {
    store.history.push_back(snapshot(store));
    prune(store);
}

int depth(const Store &store) {
    return static_cast<int>(store.history.size());
}

bool canUndo(const Store &store) {
    return !store.history.empty();
}

int rewind(Store &store, int target) {
    while (static_cast<int>(store.history.size()) > target) {
        Snapshot snap = store.history.back();
        store.history.pop_back();
        restore(store, snap);
    }
    return static_cast<int>(store.history.size());
}

vector<string> undo(Store &store) {
    if (!canUndo(store)) {
        return {"ERR EMPTY"};
    }
    int remaining = rewind(store, depth(store) - 1);
    return {"OK UNDO " + to_string(remaining)};
}
