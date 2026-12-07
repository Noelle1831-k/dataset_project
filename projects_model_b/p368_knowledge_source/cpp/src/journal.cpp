#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Snapshot& snapshot) {
    snapshots_.push_back(snapshot);
}

i64 Journal::depth() const {
    return static_cast<i64>(snapshots_.size());
}

bool Journal::canRestore(i64 steps) const {
    return steps >= 1 && steps <= static_cast<i64>(snapshots_.size());
}

bool Journal::restore(i64 steps, Snapshot& target) {
    if (!canRestore(steps)) {
        return false;
    }
    size_t index = snapshots_.size() - static_cast<size_t>(steps);
    target = snapshots_[index];
    snapshots_.erase(snapshots_.begin() + static_cast<long>(index), snapshots_.end());
    return true;
}

i64 Journal::latestVersion() const {
    if (snapshots_.empty()) {
        return -1;
    }
    return snapshots_.back().version;
}

void Journal::clear() {
    snapshots_.clear();
}
