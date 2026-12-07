#include "common.hpp"

using namespace std;

namespace engine {

void Journal::capture(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

size_t Journal::count() const {
    return snapshots_.size();
}

Status Journal::rollback(Registry &registry, i64 steps, size_t &remaining) {
    if (steps < 1 || steps > static_cast<i64>(snapshots_.size())) {
        return Status::History;
    }
    const size_t index = snapshots_.size() - static_cast<size_t>(steps);
    Snapshot saved = snapshots_[index];
    registry.restore(saved);
    snapshots_.resize(index);
    remaining = registry.size();
    return Status::Ok;
}

void Journal::clear() {
    snapshots_.clear();
}

}  // namespace engine
