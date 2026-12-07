#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::record(const Snapshot &snapshot) {
    // Bounded history drops the oldest reversible point when full.
    snapshots_.push_back(snapshot);
    if (snapshots_.size() > MAX_HISTORY) {
        snapshots_.erase(snapshots_.begin());
    }
}

Status Journal::rollback(i64 steps, Registry &registry, i64 &applied) {
    // Validate the requested depth before copying or mutating any state.
    applied = 0;
    if (steps <= 0) {
        return Status::Range;
    }
    if (snapshots_.empty()) {
        return Status::State;
    }
    if (static_cast<size_t>(steps) > snapshots_.size()) {
        return Status::Range;
    }
    const size_t index = snapshots_.size() - static_cast<size_t>(steps);
    Snapshot target = snapshots_[index];
    registry.restore(target);
    snapshots_.erase(snapshots_.begin() + static_cast<std::ptrdiff_t>(index), snapshots_.end());
    applied = steps;
    return Status::Ok;
}

} // namespace engine
