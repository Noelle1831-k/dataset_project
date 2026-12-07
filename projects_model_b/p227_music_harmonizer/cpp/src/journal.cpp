#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

i64 Journal::version() const {
    return static_cast<i64>(snapshots_.size()) - 1;
}

i64 Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
    return version();
}

bool Journal::restore(i64 target, Registry &registry) {
    if (target < 0 || target >= static_cast<i64>(snapshots_.size())) {
        return false;
    }
    registry.restore(snapshots_[static_cast<size_t>(target)]);
    snapshots_.resize(static_cast<size_t>(target) + 1);
    return true;
}

const Snapshot &Journal::latest() const {
    return snapshots_.back();
}
