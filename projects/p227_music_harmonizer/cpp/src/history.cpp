#include "app.hpp"

namespace app {

History::History(int limit_value) : limit(limit_value) {}

int History::depth() const {
    return static_cast<int>(stack.size());
}

void History::push(const Store &store) {
    if (static_cast<int>(stack.size()) >= limit) {
        stack.erase(stack.begin());
    }
    stack.push_back(store.clone());
}

void History::drop_last() {
    if (!stack.empty()) {
        stack.pop_back();
    }
}

int History::undo(Store &store) {
    if (stack.empty()) {
        return -1;
    }
    Store snapshot = stack.back();
    stack.pop_back();
    store.restore(snapshot);
    return static_cast<int>(stack.size());
}

bool commit_or_rollback(History &history, const std::string &error) {
    if (!error.empty()) {
        history.drop_last();
        return false;
    }
    return true;
}

}  // namespace app
