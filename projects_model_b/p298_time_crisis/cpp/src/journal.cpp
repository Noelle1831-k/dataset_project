#include "common.hpp"

namespace engine {
using namespace std;

bool Journal::capture(const vector<Agent> &snapshot) {
    if (entries_.size() >= limit_) return false;
    entries_.push_back(snapshot);
    return true;
}

pair<i64, size_t> Journal::rollback(Registry &registry, i64 steps) {
    if (steps <= 0 || static_cast<size_t>(steps) > entries_.size()) {
        throw CliError("EMPTY_JOURNAL");
    }
    const size_t index = entries_.size() - static_cast<size_t>(steps);
    const vector<Agent> restored = entries_[index];
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    registry.restore(restored);
    return {steps, entries_.size()};
}

size_t Journal::depth() const {
    return entries_.size();
}

const vector<Agent> *Journal::last_snapshot() const {
    return entries_.empty() ? nullptr : &entries_.back();
}
} // namespace engine
