#include "app.hpp"

void recordAction(Store &store, const std::string &kind, const Task &task) {
    pushAction(store, kind, task);
}

bool undoActions(Store &store, int count) {
    if (count < 1 || count > static_cast<int>(store.actions.size())) {
        return false;
    }
    int remaining = count;
    while (remaining > 0) {
        Action action;
        if (!popAction(store, action)) {
            return false;
        }
        if (action.kind == "ADD") {
            int index = findTask(store, action.snapshot.id);
            Task removed;
            if (index >= 0) {
                eraseTaskAt(store, index, removed);
            }
        } else {
            restoreTask(store, action.snapshot);
        }
        remaining -= 1;
    }
    return true;
}
