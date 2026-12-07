#include "app.hpp"

void History::recordAdd(const std::string &ident) {
    HistoryEntry entry;
    entry.op = "ADD";
    entry.id = ident;
    entry.has_before = false;
    entries.push_back(entry);
}

void History::recordUpdate(const Item &item) {
    HistoryEntry entry;
    entry.op = "UPDATE";
    entry.id = item.id;
    entry.before = item;
    entry.has_before = true;
    entries.push_back(entry);
}

void History::recordDelete(const Item &item) {
    HistoryEntry entry;
    entry.op = "DELETE";
    entry.id = item.id;
    entry.before = item;
    entry.has_before = true;
    entries.push_back(entry);
}

bool History::empty() const {
    return entries.empty();
}

std::string applyUndo(Store &store, History &history, std::string &op,
                      std::string &ident) {
    if (history.entries.empty()) {
        return "UNDO_EMPTY";
    }
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    op = entry.op;
    ident = entry.id;
    if (entry.op == "ADD") {
        store.remove(entry.id);
    } else {
        store.put(entry.before);
    }
    return "";
}
