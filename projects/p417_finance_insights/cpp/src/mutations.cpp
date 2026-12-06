#include "app.hpp"

using namespace std;

string addTransaction(LedgerStore &store, ActionHistory &history, const Tx &item) {
    if (!store.insert(item)) {
        return "DUP_ID";
    }
    history.recordAdd(item.id);
    return "OK";
}

string updateTransaction(LedgerStore &store, ActionHistory &history, const Tx &item) {
    Tx *target = store.find(item.id);
    if (target == nullptr) {
        return "NOT_FOUND";
    }
    Tx before = *target;
    if (!store.replace(item)) {
        return "NOT_FOUND";
    }
    history.recordChange("UPDATE", before);
    return "OK";
}

string deleteTransaction(LedgerStore &store, ActionHistory &history, int ident) {
    Tx before;
    if (!store.remove(ident, before)) {
        return "NOT_FOUND";
    }
    history.recordChange("DEL", before);
    return "OK";
}

bool applyUndo(LedgerStore &store, ActionHistory &history, ActionEntry &entry) {
    if (!history.undo(entry)) {
        return false;
    }
    if (entry.kind == "ADD") {
        Tx discarded;
        store.remove(entry.id, discarded);
    } else if (entry.kind == "UPDATE" || entry.kind == "DEL") {
        if (entry.has_before) {
            store.restore(entry.before);
        }
    }
    return true;
}
