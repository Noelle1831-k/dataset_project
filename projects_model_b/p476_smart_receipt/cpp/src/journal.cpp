#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t capacity) : capacity_(capacity) {}

bool Journal::record(const Registry &registry) {
    if (snapshots_.size() >= capacity_) {
        return false;
    }
    snapshots_.push_back(registry.snapshot());
    return true;
}

bool Journal::rollback(Registry &registry, i64 steps) {
    if (steps == 0) {
        return true;
    }
    if (steps < 0 || static_cast<size_t>(steps) > snapshots_.size()) {
        return false;
    }
    size_t restoreAt = snapshots_.size() - static_cast<size_t>(steps);
    registry.restore(snapshots_[restoreAt]);
    snapshots_.erase(snapshots_.begin() + static_cast<long>(restoreAt), snapshots_.end());
    return true;
}

size_t Journal::depth() const {
    return snapshots_.size();
}
