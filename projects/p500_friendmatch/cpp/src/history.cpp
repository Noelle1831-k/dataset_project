#include "app.hpp"
using namespace std;

void historyInit(History &history) {
    history.limit = MAX_HISTORY;
    history.entries.clear();
}

void historyRecord(History &history, const string &action, const Store &store) {
    HistoryEntry entry;
    entry.action = action;
    storeSnapshot(store, entry.snapshot);
    history.entries.push_back(entry);
    while ((int)history.entries.size() > history.limit) {
        history.entries.erase(history.entries.begin());
    }
}

bool historyUndo(History &history, Store &store, string &action) {
    if (history.entries.empty()) {
        return false;
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    storeRestore(store, entry.snapshot);
    action = entry.action;
    return true;
}

int historyDepth(const History &history) {
    return (int)history.entries.size();
}
