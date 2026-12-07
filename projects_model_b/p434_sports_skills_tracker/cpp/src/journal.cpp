#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const State &state) {
    states_.push_back(state);
}

bool Journal::undo(i64 steps, State &out) {
    if (steps < 1 || static_cast<size_t>(steps) > states_.size()) return false;
    size_t count = static_cast<size_t>(steps);
    size_t start = states_.size() - count;
    out = states_[start];
    states_.erase(states_.begin() + static_cast<long>(start), states_.end());
    return true;
}

size_t Journal::size() const {
    return states_.size();
}

bool Journal::empty() const {
    return states_.empty();
}

const State *Journal::peek() const {
    if (states_.empty()) return nullptr;
    return &states_.back();
}
