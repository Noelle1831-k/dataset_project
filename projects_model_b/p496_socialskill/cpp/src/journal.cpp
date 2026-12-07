#include "common.hpp"

namespace engine {

constexpr std::size_t MAX_SNAPSHOTS = 100;

void JournalLog::capture(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
    if (snapshots_.size() > MAX_SNAPSHOTS) snapshots_.pop_front();
}

i64 JournalLog::depth() const {
    return static_cast<i64>(snapshots_.size());
}

i64 JournalLog::rollback(Registry &registry, i64 steps) {
    if (snapshots_.empty()) throw ProtocolError("EMPTY");
    if (steps > static_cast<i64>(snapshots_.size())) throw ProtocolError("HISTORY");
    std::size_t index = snapshots_.size() - static_cast<std::size_t>(steps);
    Snapshot saved = snapshots_[index];
    snapshots_.erase(snapshots_.begin() + index, snapshots_.end());
    registry.restore(saved);
    return steps;
}

}  // namespace engine
