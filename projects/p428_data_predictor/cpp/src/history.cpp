#include "app.hpp"

void history_record_add(History &history, int record_id) {
    HistoryAction action;
    action.kind = "add";
    action.id = record_id;
    history.actions.push_back(action);
}

void history_record_update(History &history, const Row &old_row) {
    HistoryAction action;
    action.kind = "update";
    action.id = old_row.id;
    action.old_row = old_row;
    history.actions.push_back(action);
}

void history_record_delete(History &history, const Row &old_row) {
    HistoryAction action;
    action.kind = "delete";
    action.id = old_row.id;
    action.old_row = old_row;
    history.actions.push_back(action);
}

std::string history_undo(Store &store, History &history) {
    if (history.actions.empty()) {
        return "ERR HISTORY";
    }
    HistoryAction action = history.actions.back();
    history.actions.pop_back();
    if (action.kind == "add") {
        return store_remove(store, action.id) ? "OK" : "ERR STATE";
    }
    if (action.kind == "update") {
        return store_replace(store, action.old_row) ? "OK" : "ERR STATE";
    }
    if (action.kind == "delete") {
        return store_add(store, action.old_row) ? "OK" : "ERR STATE";
    }
    return "ERR STATE";
}
