#include "app.hpp"

void History::record(const Store &store) {
    stack.push_back(store.clone());
    if (stack.size() > 200) {
        stack.erase(stack.begin());
    }
}

bool History::undo(Store &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    return true;
}

bool History::canUndo() const {
    return !stack.empty();
}

std::size_t History::depth() const {
    return stack.size();
}
