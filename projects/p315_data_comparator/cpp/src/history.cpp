#include "app.hpp"

void History::push(Store &store) {
    stack.push_back(store);
    while (stack.size() > (size_t)MAX_HISTORY) {
        stack.erase(stack.begin());
    }
}

long long History::depth() const {
    return (long long)stack.size();
}

long long History::undo(Store &store, long long count) {
    Store restored;
    long long applied = 0;
    for (long long i = 0; i < count; i += 1) {
        if (stack.empty()) {
            break;
        }
        restored = stack.back();
        stack.pop_back();
        applied += 1;
    }
    if (applied > 0) {
        store = restored;
    }
    return applied;
}

void History::clear() {
    stack.clear();
}
