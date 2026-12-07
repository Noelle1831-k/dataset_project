#include "app.hpp"

std::vector<std::string> mutateAdd(Store &store, History &history,
                                   const std::string &ident,
                                   const std::string &metric, long long value) {
    Item item{ident, metric, value};
    if (!storeAdd(store, item)) {
        return {"ERR DUP"};
    }
    historyRecordAdd(history, item);
    return {"OK ADD " + ident};
}

std::vector<std::string> mutateUpdate(Store &store, History &history,
                                      const std::string &ident, long long value) {
    long long old_value = 0;
    if (!storeUpdate(store, ident, value, old_value)) {
        return {"ERR MISSING"};
    }
    historyRecordUpdate(history, ident, old_value);
    return {"OK UPDATE " + ident + " " + std::to_string(value)};
}

std::vector<std::string> mutateDelete(Store &store, History &history,
                                      const std::string &ident) {
    Item removed;
    if (!storeRemove(store, ident, removed)) {
        return {"ERR MISSING"};
    }
    historyRecordDelete(history, removed);
    return {"OK DEL " + ident};
}

std::vector<std::string> mutateUndo(Store &store, History &history) {
    if (historyEmpty(history)) {
        return {"ERR EMPTY"};
    }
    HistoryEntry action;
    if (!historyUndo(store, history, action)) {
        return {"ERR EMPTY"};
    }
    return {"OK UNDO " + action.kind + " " + action.ident};
}
