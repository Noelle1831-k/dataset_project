#include "common.hpp"
using namespace std;
using namespace engine;

bool Journal::hasVersion(int version) const {
    return version >= 0 && version < static_cast<int>(snapshots_.size());
}

bool Journal::canRollback(const Registry &registry, i64 steps) const {
    const i64 target = static_cast<i64>(registry.version()) - steps;
    return target >= 0 && hasVersion(static_cast<int>(target));
}

void Journal::capture(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

i64 Journal::rollback(Registry &registry, i64 steps) {
    const i64 target = static_cast<i64>(registry.version()) - steps;
    if (!canRollback(registry, steps)) throw ProtoError("ERR ROLLBACK");
    registry.restore(snapshots_[static_cast<size_t>(target)]);
    snapshots_.resize(static_cast<size_t>(target) + 1);
    return target;
}
