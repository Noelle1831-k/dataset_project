#include "app.hpp"

void History::record(const Store &current) {
    states.push_back(current.clone());
    if (static_cast<int>(states.size()) > MAX_HISTORY) {
        states.erase(states.begin());
    }
}

bool History::undo(Store &current) {
    if (states.empty()) {
        return false;
    }
    Store saved = states.back();
    states.pop_back();
    current.restore(saved);
    return true;
}

int History::depth() const {
    return static_cast<int>(states.size());
}

void History::clear() {
    states.clear();
}
