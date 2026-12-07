#include "app.hpp"

using namespace std;

HistoryEntry::HistoryEntry() {
    kind = "";
    id = 0;
}

History::History() {
    dropped = 0;
}

void History::push(const HistoryEntry &entry) {
    entries.push_back(entry);
    while ((int)entries.size() > MAX_HISTORY) {
        entries.erase(entries.begin());
        dropped += 1;
    }
}

bool History::pop(HistoryEntry &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

bool History::restore(const HistoryEntry &entry, Store &store) {
    if (entry.kind == "ADD") {
        return store.drop(entry.id);
    }
    if (entry.kind == "UPDATE") {
        Item *target = store.get(entry.item.id);
        if (target == NULL) {
            return false;
        }
        target->qty = entry.item.qty;
        target->value = entry.item.value;
        target->expires = entry.item.expires;
        store.revision += 1;
        return true;
    }
    if (entry.kind == "REMOVE") {
        store.put(entry.item);
        return true;
    }
    if (entry.kind == "TICK") {
        bool restored = false;
        for (int i = 0; i < (int)entry.touched.size(); i++) {
            Item *target = store.get(entry.touched[i].first);
            if (target == NULL) {
                continue;
            }
            target->expires = entry.touched[i].second;
            restored = true;
        }
        if (restored) {
            store.revision += 1;
        }
        return restored;
    }
    return false;
}

bool undoLast(Store &store, History &journal, string &kind, string &err) {
    HistoryEntry entry;
    kind = "";
    err = "";
    if (!journal.pop(entry)) {
        err = "EMPTY_HISTORY";
        return false;
    }
    journal.restore(entry, store);
    kind = entry.kind;
    return true;
}
