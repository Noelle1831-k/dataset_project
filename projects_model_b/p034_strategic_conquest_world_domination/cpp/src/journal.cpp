#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::push(const string& label, const GameState& state) {
    entries_.push_back(make_pair(label, state));
    if (entries_.size() > limit_) {
        entries_.erase(entries_.begin());
    }
}

bool Journal::rollback(i64 steps, GameState* out) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        return false;
    }
    size_t index = entries_.size() - static_cast<size_t>(steps);
    *out = entries_[index].second;
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    return true;
}

size_t Journal::size() const {
    return entries_.size();
}
