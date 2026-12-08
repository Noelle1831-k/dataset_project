#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() { snapshots_.clear(); }

void Journal::record(const Snapshot& snapshot) {
    snapshots_.push_back(snapshot);
    if (snapshots_.size() > 50) snapshots_.erase(snapshots_.begin());
}

bool Journal::can_rewind(i64 steps) const {
    if (steps < 1) return false;
    return static_cast<size_t>(steps) <= snapshots_.size();
}

bool Journal::rewind(i64 steps, Snapshot& target) {
    if (!can_rewind(steps)) return false;
    size_t index = snapshots_.size() - static_cast<size_t>(steps);
    target = snapshots_[index];
    snapshots_.resize(index);
    return true;
}

size_t Journal::size() const { return snapshots_.size(); }
