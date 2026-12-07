#include "app.hpp"

void History::clear() {
    stack_.clear();
}

void History::push(const Snapshot &snap) {
    if (stack_.size() >= MAX_DEPTH) {
        stack_.erase(stack_.begin());
    }
    stack_.push_back(snap);
}

bool History::undo(GameState &state) {
    if (stack_.empty()) {
        return false;
    }
    Snapshot snap = stack_.back();
    stack_.pop_back();
    restore(state, snap);
    return true;
}

std::size_t History::depth() const {
    return stack_.size();
}
