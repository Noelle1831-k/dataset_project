#include "app.hpp"

using namespace std;

void historyPush(History &history, const Store &snapshot) {
    history.stack.push_back(snapshot.tasks);
    while (history.stack.size() > static_cast<size_t>(HISTORY_DEPTH)) {
        history.stack.erase(history.stack.begin());
    }
}

void historyRecord(History &history, Store &store) {
    Store snapshot = storeSnapshot(store);
    historyPush(history, snapshot);
}

Result historyUndo(History &history, Store &store) {
    if (history.stack.empty()) {
        return errResult("ERR EMPTY");
    }
    store.tasks = history.stack.back();
    history.stack.pop_back();
    return okResult("OK UNDO");
}

int historyDepth(const History &history) {
    return static_cast<int>(history.stack.size());
}
