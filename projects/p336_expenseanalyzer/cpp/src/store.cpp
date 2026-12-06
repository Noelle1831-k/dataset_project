#include "app.hpp"

void storeInit(Store &store) {
    store.entries.clear();
    store.limit = 0;
    store.nextId = 1;
}

Entry *storeFindMutable(Store &store, int eid) {
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        if (store.entries[i].eid == eid) {
            return &store.entries[i];
        }
    }
    return nullptr;
}

int storeFindIndex(const Store &store, int eid) {
    int index = 0;
    while (index < (int)store.entries.size()) {
        if (store.entries[index].eid == eid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Entry storeInsert(Store &store, const string &kind, const string &category, int amount, bool hasNote, const string &note) {
    Entry entry;
    entry.eid = store.nextId;
    entry.kind = kind;
    entry.category = category;
    entry.amount = amount;
    entry.hasNote = hasNote;
    entry.note = note;
    store.entries.push_back(entry);
    store.nextId += 1;
    return entry;
}

bool storeRemoveAt(Store &store, int index) {
    if (index < 0 || index >= (int)store.entries.size()) {
        return false;
    }
    store.entries.erase(store.entries.begin() + index);
    return true;
}

Snapshot storeSnapshot(const Store &store) {
    Snapshot snap;
    snap.entries = store.entries;
    snap.limit = store.limit;
    snap.nextId = store.nextId;
    return snap;
}

void storeRestore(Store &store, const Snapshot &snap) {
    store.entries = snap.entries;
    store.limit = snap.limit;
    store.nextId = snap.nextId;
}
