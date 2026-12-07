#include "app.hpp"

void history_push(History &history, const Store &store, const std::string &label) {
    history.stack.push_back(store);
    history.labels.push_back(label);
    if (static_cast<int>(history.stack.size()) > MAX_HISTORY) {
        history.stack.erase(history.stack.begin());
        if (!history.labels.empty()) {
            history.labels.erase(history.labels.begin());
        }
    }
}

int history_depth(const History &history) {
    return static_cast<int>(history.stack.size());
}

bool history_undo(History &history, Store &current, Store &out) {
    if (history.stack.empty()) {
        return false;
    }
    out = history.stack.back();
    history.stack.pop_back();
    if (!history.labels.empty()) {
        history.labels.pop_back();
    }
    (void)current;
    return true;
}
