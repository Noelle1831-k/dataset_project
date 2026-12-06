#include "app.hpp"

void trim_history(History &history) {
    while (static_cast<int>(history.stack.size()) > MAX_HISTORY) {
        history.stack.erase(history.stack.begin());
    }
}

void push_history(History &history, const State &state) {
    history.stack.push_back(state);
    trim_history(history);
}

bool history_empty(const History &history) {
    return history.stack.empty();
}

long long undo_history(History &history, State &state) {
    if (history.stack.empty()) {
        return -1;
    }
    state = history.stack.back();
    history.stack.pop_back();
    return static_cast<long long>(history.stack.size());
}

long long history_depth(const History &history) {
    return static_cast<long long>(history.stack.size());
}
