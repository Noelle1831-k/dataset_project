#include "app.hpp"

string mutateAdd(Store &store, History &hist, const string &kind, const string &category, int amount, bool hasNote, const string &note) {
    historyPush(hist, storeSnapshot(store));
    Entry entry = storeInsert(store, kind, category, amount, hasNote, note);
    return "OK " + to_string(entry.eid);
}

string mutateUpdate(Store &store, History &hist, int eid, int amount) {
    Entry *entry = storeFindMutable(store, eid);
    if (entry == nullptr) {
        return "ERR NOTFOUND " + to_string(eid);
    }
    historyPush(hist, storeSnapshot(store));
    entry->amount = amount;
    return "OK " + to_string(entry->eid);
}

string mutateDelete(Store &store, History &hist, int eid) {
    int index = storeFindIndex(store, eid);
    if (index < 0) {
        return "ERR NOTFOUND " + to_string(eid);
    }
    historyPush(hist, storeSnapshot(store));
    storeRemoveAt(store, index);
    return "OK " + to_string(eid);
}

string mutateLimit(Store &store, History &hist, int limit) {
    historyPush(hist, storeSnapshot(store));
    store.limit = limit;
    return "OK " + to_string(store.limit);
}

string mutateUndo(Store &store, History &hist) {
    Snapshot snap;
    if (!historyPop(hist, snap)) {
        return "ERR STATE";
    }
    storeRestore(store, snap);
    return "OK undo " + to_string((int)store.entries.size());
}
