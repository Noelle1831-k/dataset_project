#include "common.hpp"

namespace engine {

void JournalLog::record(const State &state) {
    if (static_cast<int>(snapshots_.size()) >= JOURNAL_LIMIT) {
        throw Failure(Status::Limit);
    }
    snapshots_.push_back(snapshot_state(state));
}

Snapshot JournalLog::rollback(i64 steps) {
    if (snapshots_.empty()) {
        throw Failure(Status::Empty);
    }
    if (steps > static_cast<i64>(snapshots_.size())) {
        throw Failure(Status::Range);
    }
    std::size_t index = snapshots_.size() - static_cast<std::size_t>(steps);
    Snapshot restored = snapshots_[index];
    snapshots_.erase(snapshots_.begin() + static_cast<std::ptrdiff_t>(index),
                     snapshots_.end());
    return restored;
}

void JournalLog::clear() {
    snapshots_.clear();
}

std::size_t JournalLog::count() const {
    return snapshots_.size();
}

} // namespace engine
