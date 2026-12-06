#include "app.hpp"

History newHistory() {
    History history;
    return history;
}

void recordAction(History &history, const std::string &action,
                  const std::string &id, const Entry *before, bool has_before) {
    Action record;
    record.action = action;
    record.id = id;
    record.has_before = has_before;
    if (before != nullptr) {
        record.before = *before;
    }
    history.push_back(record);
}

bool undoLast(Store &store, History &history, Action &record) {
    if (history.empty()) {
        return false;
    }
    record = history.back();
    history.pop_back();
    Entry scratch;
    if (record.action == "ADD") {
        storeRemove(store, record.id, scratch);
    } else if (record.action == "UPDATE") {
        if (record.has_before) {
            store.items[record.id] = record.before;
        }
    } else if (record.action == "DELETE") {
        if (record.has_before && !storeExists(store, record.id)) {
            storeInsert(store, record.before);
        }
    }
    return true;
}
