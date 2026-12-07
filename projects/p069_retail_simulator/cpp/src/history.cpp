#include "app.hpp"

using namespace std;

void trimHistory(vector<Snapshot> &history) {
    while (static_cast<long long>(history.size()) >= MAX_HISTORY) {
        history.erase(history.begin());
    }
}

void recordSnapshot(Store &store) {
    if (!store.ready) {
        return;
    }
    trimHistory(store.history);
    store.history.push_back(makeSnapshot(store));
}

int historyDepth(const Store &store) {
    int depth = 0;
    size_t index = 0;
    while (index < store.history.size()) {
        depth += 1;
        index += 1;
    }
    return depth;
}

string undoLast(Store &store, int count) {
    int depth = historyDepth(store);
    if (count < 1 || count > depth) {
        return "ERR_HISTORY";
    }
    int reverted = 0;
    while (reverted < count) {
        Snapshot snap = store.history.back();
        store.history.pop_back();
        restoreSnapshot(store, snap);
        reverted += 1;
    }
    return "";
}
