#include "app.hpp"

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::push(const HistoryEntry &entry) {
    entries.push_back(entry);
    if (static_cast<int>(entries.size()) > limit) {
        entries.erase(entries.begin());
    }
}

void History::recordAdd(const std::string &rid) {
    HistoryEntry entry;
    entry.kind = "add";
    entry.id = rid;
    push(entry);
}

void History::recordDelete(const Record &rec) {
    HistoryEntry entry;
    entry.kind = "del";
    entry.rec = rec;
    push(entry);
}

void History::recordUpdate(const Record &rec) {
    HistoryEntry entry;
    entry.kind = "upd";
    entry.rec = rec;
    push(entry);
}

void History::recordDone(const std::string &rid, int prevActual) {
    HistoryEntry entry;
    entry.kind = "done";
    entry.id = rid;
    entry.prev = prevActual;
    push(entry);
}

bool History::undo(Store &store, int &left) {
    if (entries.empty()) {
        left = store.count();
        return false;
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "add") {
        store.remove(entry.id);
    } else if (entry.kind == "del") {
        store.insert(entry.rec);
    } else if (entry.kind == "upd") {
        store.replace(entry.rec);
    } else {
        Record *rec = store.get(entry.id);
        if (rec != nullptr) {
            rec->actual = entry.prev;
        }
    }
    left = store.count();
    return true;
}
