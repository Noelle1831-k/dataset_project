#include "app.hpp"

using namespace std;

void pushHistory(History &history, const Store &store,
                 const string &action, int targetId) {
    HistoryEntry entry;
    entry.action = action;
    entry.targetId = targetId;
    entry.assets = store.assets;
    entry.alerts = store.alerts;
    entry.nextAlertId = store.nextAlertId;
    history.push_back(entry);
}

string undoCommand(History &history, Store &store) {
    if (!canUndo(history)) {
        return "ERR EMPTY";
    }
    HistoryEntry entry = history.back();
    history.pop_back();
    store.assets = entry.assets;
    store.alerts = entry.alerts;
    store.nextAlertId = entry.nextAlertId;
    return "OK UNDO " + entry.action + " " + to_string(entry.targetId);
}

bool canUndo(const History &history) {
    return !history.empty();
}

int historyDepth(const History &history) {
    return static_cast<int>(history.size());
}

const HistoryEntry *latestEntry(const History &history) {
    if (history.empty()) {
        return nullptr;
    }
    return &history.back();
}

void clearHistory(History &history) {
    history.clear();
}
