#include "app.hpp"

void historyRecord(TripHistory &history, const std::string &op,
                   const Route *before, const Route *after) {
    if (history.actions.size() >= 500) {
        history.actions.erase(history.actions.begin());
    }
    HistoryAction action;
    action.op = op;
    if (before != nullptr) {
        action.hasBefore = true;
        action.before = *before;
    }
    if (after != nullptr) {
        action.hasAfter = true;
        action.after = *after;
    }
    history.actions.push_back(action);
}

std::vector<std::string> historyUndo(TripHistory &history, TripStore &store) {
    if (history.actions.empty()) {
        return {"ERR EMPTY_HISTORY"};
    }
    HistoryAction action = history.actions.back();
    history.actions.pop_back();
    if (action.op == "ADD") {
        if (action.hasAfter) {
            storeRemove(store, action.after.rid);
        }
        return {"OK UNDO ADD " + std::to_string(action.after.rid)};
    }
    if (action.op == "DEL") {
        if (action.hasBefore && findRoute(store, action.before.rid) == nullptr) {
            storeInsert(store, action.before);
        }
        return {"OK UNDO DEL " + std::to_string(action.before.rid)};
    }
    if (action.hasBefore) {
        storeInsert(store, action.before);
        return {"OK UNDO UPDATE " + std::to_string(action.before.rid)};
    }
    return {"ERR EMPTY_HISTORY"};
}
