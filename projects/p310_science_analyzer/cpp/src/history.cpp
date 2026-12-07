#include "app.hpp"

void historyRecordAdd(History &history, const Item &item) {
    HistoryEntry entry{"ADD", item.ident, item, 0, true};
    history.entries.push_back(entry);
}

void historyRecordUpdate(History &history, const std::string &ident,
                         long long old_value) {
    HistoryEntry entry{"UPDATE", ident, Item{ident, "", 0}, old_value, false};
    history.entries.push_back(entry);
}

void historyRecordDelete(History &history, const Item &item) {
    HistoryEntry entry{"DEL", item.ident, item, 0, true};
    history.entries.push_back(entry);
}

bool historyEmpty(const History &history) {
    return history.entries.empty();
}

bool historyUndo(Store &store, History &history, HistoryEntry &action) {
    if (history.entries.empty()) {
        return false;
    }
    action = history.entries.back();
    history.entries.pop_back();
    if (action.kind == "ADD") {
        Item removed;
        storeRemove(store, action.ident, removed);
    } else if (action.kind == "UPDATE") {
        long long old_value = 0;
        storeUpdate(store, action.ident, action.old_value, old_value);
    } else {
        storeRestore(store, action.item);
    }
    return true;
}

std::size_t historyDepth(const History &history) {
    return history.entries.size();
}
