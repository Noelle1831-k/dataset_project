#include "app.hpp"

#include <vector>

void history_init(History& history) {
    history.entries.clear();
}

void history_record(History& history, const std::string& kind, const std::string& id, const Shot& old) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.old = old;
    history.entries.push_back(entry);
}

bool history_pop(History& history, HistoryEntry& out) {
    if (history.entries.empty()) {
        return false;
    }
    out = history.entries.back();
    history.entries.pop_back();
    return true;
}

bool history_undo(Store& store, History& history, HistoryEntry& out) {
    bool found = history_pop(history, out);
    if (!found) {
        return false;
    }
    if (out.kind == "ADD") {
        store_remove(store, out.id);
    } else {
        store_restore(store, out.old);
    }
    return true;
}
