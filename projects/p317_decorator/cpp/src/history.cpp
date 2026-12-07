#include "app.hpp"

History::History(std::size_t cap) : limit(cap) {
}

void History::remember(const Store &store) {
    if (stack.size() >= limit) {
        stack.erase(stack.begin());
    }
    stack.push_back(store.snapshot());
}

std::size_t History::depth() const {
    return stack.size();
}

bool History::undo(Store &store, int count) {
    if (count < 1 || static_cast<std::size_t>(count) > stack.size()) {
        return false;
    }
    std::size_t target = stack.size() - static_cast<std::size_t>(count);
    Snapshot snapshot = stack[target];
    store.restore(snapshot);
    stack.erase(stack.begin() + static_cast<std::ptrdiff_t>(target), stack.end());
    return true;
}

void History::clear() {
    stack.clear();
}
