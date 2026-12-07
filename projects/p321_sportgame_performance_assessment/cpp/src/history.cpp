#include "app.hpp"

void pushAction(Store &store, const UndoAction &action) {
    store.history.push_back(action);
}

std::string undoLast(Store &store) {
    if (store.history.empty()) {
        return "ERR NO_UNDO";
    }
    UndoAction action = store.history.back();
    store.history.pop_back();
    if (action.kind == "ADD") {
        std::map<std::string, Athlete>::iterator it = store.athletes.find(action.athId);
        if (it != store.athletes.end()) {
            store.athletes.erase(it);
        }
        return "OK UNDO ADD " + action.athId;
    }
    if (action.kind == "RECORD") {
        store.detachRecord(action.rid);
        return "OK UNDO RECORD " + std::to_string(action.rid);
    }
    if (action.kind == "EDIT") {
        PerformanceRecord *rec = store.findRecord(action.rid);
        if (rec != NULL) {
            rec->goals = action.prevGoals;
            rec->assists = action.prevAssists;
            rec->minutes = action.prevMinutes;
            rec->shots = action.prevShots;
        }
        return "OK UNDO EDIT " + std::to_string(action.rid);
    }
    if (action.kind == "DEL") {
        store.attachRecord(action.snap);
        return "OK UNDO DEL " + std::to_string(action.rid);
    }
    return "ERR NO_UNDO";
}
