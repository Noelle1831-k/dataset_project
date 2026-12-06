#include "app.hpp"

namespace {
const std::size_t MAX_HISTORY = 100;
}

void history_record(History &history, const std::string &op, const Record *before, const Record *after) {
    if (history.actions.size() >= MAX_HISTORY) {
        history.actions.erase(history.actions.begin());
    }
    Action action;
    action.op = op;
    action.has_before = before != nullptr;
    action.has_after = after != nullptr;
    if (action.has_before) {
        action.before = *before;
    }
    if (action.has_after) {
        action.after = *after;
    }
    history.actions.push_back(action);
}

bool history_undo(History &history, Store &store, std::string &op, std::string &ident) {
    if (history.actions.empty()) {
        return false;
    }
    Action action = history.actions.back();
    history.actions.pop_back();
    if (action.op == "add") {
        store_remove(store, action.after.id);
    } else if (action.op == "remove") {
        store_add(store, action.before);
    } else {
        store_replace(store, action.before);
    }
    op = action.op;
    ident = action.has_before ? action.before.id : action.after.id;
    return true;
}
