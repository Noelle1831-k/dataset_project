#include "common.hpp"

namespace engine {

Snapshot Journal::capture(const Registry &registry) const {
    return registry.export_state();
}

void Journal::commit(const Snapshot &snapshot) {
    snapshots_.push_back(snapshot);
}

std::size_t Journal::depth() const {
    return snapshots_.size();
}

std::string Journal::rollback(Registry &registry, i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(snapshots_.size())) {
        fail(Status::Rollback);
    }
    const std::size_t offset =
        snapshots_.size() - static_cast<std::size_t>(steps);
    registry.restore_state(snapshots_[offset]);
    snapshots_.erase(snapshots_.begin() + static_cast<std::ptrdiff_t>(offset),
                     snapshots_.end());
    std::ostringstream output;
    output << "OK ROLLBACK steps=" << steps
           << " remaining=" << snapshots_.size();
    return output.str();
}

}  // namespace engine
