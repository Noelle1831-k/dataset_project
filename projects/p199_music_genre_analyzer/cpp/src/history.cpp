#include "app.hpp"

void History::record(const std::string &op, int trackId, bool hasBefore,
                     const Track &before) {
    Action action;
    action.op = op;
    action.trackId = trackId;
    action.hasBefore = hasBefore;
    action.before = before;
    stack.push_back(action);
    if (stack.size() > 10000) {
        stack.erase(stack.begin());
    }
}

bool History::undo(Store &store, std::string &op, int &trackId) {
    if (stack.empty()) {
        return false;
    }
    Action action = stack.back();
    stack.pop_back();
    if (action.op == "ADD") {
        store.remove(action.trackId);
    } else if (action.op == "DEL") {
        store.add(action.before);
    } else {
        Track *current = store.get(action.trackId);
        if (current == NULL) {
            if (action.hasBefore) {
                store.add(action.before);
            }
        } else {
            *current = action.before;
        }
    }
    op = action.op;
    trackId = action.trackId;
    return true;
}
