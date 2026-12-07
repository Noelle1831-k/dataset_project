#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    entries_.clear();
}

void Journal::record(const string &label, const GameState &state) {
    entries_.push_back({label, clone_state(state)});
}

size_t Journal::length() const {
    return entries_.size();
}

Status Journal::rewind(i64 steps, GameState &restored) {
    if (steps <= 0 || static_cast<size_t>(steps) > entries_.size()) {
        return Status::NoHistory;
    }
    const size_t target = entries_.size() - static_cast<size_t>(steps);
    restored = clone_state(entries_[target].state);
    entries_.erase(entries_.begin() + static_cast<long>(target), entries_.end());
    return Status::Ok;
}

string Journal::last_label() const {
    return entries_.empty() ? "" : entries_.back().label;
}
