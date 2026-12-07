#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::reset(const Snapshot& snapshot) {
    snapshots_.clear();
    snapshots_.push_back(snapshot);
}

bool Journal::can_checkpoint() const {
    return static_cast<int>(snapshots_.size()) < MAX_SNAPSHOTS;
}

void Journal::checkpoint(const Snapshot& snapshot) {
    if (!can_checkpoint()) throw EngineError(Status::Full);
    snapshots_.push_back(snapshot);
}

Snapshot Journal::restore(i64 target_revision) const {
    if (target_revision < 0 || target_revision >= static_cast<i64>(snapshots_.size())) {
        throw EngineError(Status::Empty);
    }
    return snapshots_[static_cast<size_t>(target_revision)];
}

void Journal::truncate(i64 target_revision) {
    i64 keep = std::max<i64>(0, target_revision) + 1;
    if (keep < static_cast<i64>(snapshots_.size())) {
        snapshots_.resize(static_cast<size_t>(keep));
    }
}

i64 Journal::size() const { return static_cast<i64>(snapshots_.size()); }
