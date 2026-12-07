#include "app.hpp"

using namespace std;

void history_record(History &history, const Store &store, const string &operation) {
    HistoryEntry entry;
    entry.operation = operation;
    entry.snapshot = clone_store(store);
    history.entries.push_back(entry);
    while (static_cast<int>(history.entries.size()) > HISTORY_LIMIT) {
        history.entries.erase(history.entries.begin());
    }
}

bool history_undo(History &history, Store &store, string &operation) {
    if (history.entries.empty()) {
        return false;
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    store = entry.snapshot;
    operation = entry.operation;
    return true;
}
