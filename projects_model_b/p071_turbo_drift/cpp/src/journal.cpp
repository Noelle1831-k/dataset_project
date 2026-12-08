#include "common.hpp"
using namespace std;
using namespace engine;

Journal::Journal(Registry &registry) : registry_(registry) {}

void Journal::capture() {
    snapshots_.push_back(registry_.snapshot());
}

size_t Journal::depth() const {
    return snapshots_.size();
}

bool Journal::can_rollback(i64 steps) const {
    if (steps < 1) return false;
    return steps <= static_cast<i64>(snapshots_.size());
}

i64 Journal::rollback(i64 steps) {
    if (steps < 1) throw Fault(Status::BadArg);
    if (steps > static_cast<i64>(snapshots_.size())) throw Fault(Status::Empty);
    size_t offset = snapshots_.size() - static_cast<size_t>(steps);
    map<string, Car> target = snapshots_[offset];
    registry_.restore(target);
    snapshots_.erase(snapshots_.begin() + static_cast<long>(offset), snapshots_.end());
    return steps;
}
