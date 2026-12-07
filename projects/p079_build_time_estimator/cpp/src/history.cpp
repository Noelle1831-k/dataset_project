#include "app.hpp"

#include <string>

using namespace std;

History init_history() {
    History history;
    return history;
}

void record_action(History &history, const string &kind, const string &id,
                   int field, ll old_value, const Item *snapshot) {
    Action action;
    action.kind = kind;
    action.id = id;
    action.field = field;
    action.old_value = old_value;
    if (snapshot != NULL) {
        action.has_snapshot = true;
        action.snapshot = *snapshot;
    }
    history.actions.push_back(action);
}

string cmd_undo(Store &store, History &history) {
    if (history.actions.empty()) {
        return "ERR NO_UNDO";
    }
    Action action = history.actions.back();
    history.actions.pop_back();
    if (action.kind == "ADD") {
        if (!remove_item(store, action.id)) {
            return "ERR NOT_FOUND";
        }
        return "OK UNDO ADD " + action.id;
    }
    if (action.kind == "SET") {
        Item *item = find_item(store, action.id);
        if (item == NULL) {
            return "ERR NOT_FOUND";
        }
        set_field(*item, action.field, action.old_value);
        return "OK UNDO SET " + action.id;
    }
    if (action.kind == "DEL") {
        if (!action.has_snapshot) {
            return "ERR NOT_FOUND";
        }
        if (restore_item(store, action.snapshot) == NULL) {
            return "ERR EXISTS";
        }
        return "OK UNDO DEL " + action.id;
    }
    return "ERR NO_UNDO";
}
