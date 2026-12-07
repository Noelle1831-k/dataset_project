#include "app.hpp"

using namespace std;

History::History(int depth) : depth_(depth) {}

void History::push(const State &state) {
    if (depth_ <= 0) {
        return;
    }
    if (static_cast<int>(stack_.size()) >= depth_) {
        stack_.erase(stack_.begin());
    }
    stack_.push_back(state.clone());
}

const State *History::last() const {
    if (stack_.empty()) {
        return NULL;
    }
    return &stack_.back();
}

bool History::pop() {
    if (stack_.empty()) {
        return false;
    }
    stack_.pop_back();
    return true;
}

int History::size() const {
    return static_cast<int>(stack_.size());
}

bool History::empty() const {
    return stack_.empty();
}
