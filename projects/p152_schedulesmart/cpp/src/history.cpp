#include "app.hpp"

int historyDepth(const History &history) {
    return (int)history.frames.size();
}

void historyClear(History &history) {
    history.frames.clear();
}

void historyRecord(History &history, const Store &store) {
    history.frames.push_back(storeSnapshot(store));
    while (historyDepth(history) > HISTORY_LIMIT) {
        history.frames.erase(history.frames.begin());
    }
}

bool historyUndo(History &history, Store &store) {
    if (historyDepth(history) == 0) {
        return false;
    }
    Snapshot snap = history.frames.back();
    history.frames.pop_back();
    storeRestore(store, snap);
    return true;
}
