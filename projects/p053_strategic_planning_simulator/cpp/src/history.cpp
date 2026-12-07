#include "app.hpp"

History::History() {
    stack.clear();
}

void History::clear() {
    stack.clear();
}

void History::push(const Snapshot &snap) {
    stack.push_back(snap);
    while (stack.size() > 64) {
        stack.erase(stack.begin());
    }
}

bool History::undo(Store &store) {
    if (stack.empty()) {
        return false;
    }
    Snapshot snap = stack.back();
    stack.pop_back();
    restore(store, snap);
    return true;
}

size_t History::size() const {
    return stack.size();
}
