#include "app.hpp"

namespace paintpal {
namespace history {

void record(Store &state, const std::string &kind, const std::string &ident,
            const Item *previous) {
    if (state.history.size() >= 1000) {
        state.history.erase(state.history.begin());
    }
    Action action;
    action.kind = kind;
    action.id = ident;
    action.has_previous = previous != nullptr;
    if (previous != nullptr) {
        action.previous = *previous;
    }
    state.history.push_back(action);
}

std::vector<std::string> undo(Store &state) {
    if (state.history.empty()) {
        return {"ERR EMPTY"};
    }
    Action action = state.history.back();
    state.history.pop_back();
    if (action.kind == "ADD") {
        store::remove_item(state, action.id);
    } else if (action.kind == "UPDATE") {
        if (action.has_previous) {
            store::replace_item(state, action.previous);
        }
    } else if (action.has_previous) {
        store::insert_item(state, action.previous);
    }
    return {"OK UNDO " + action.kind + " " + action.id};
}

}
}
