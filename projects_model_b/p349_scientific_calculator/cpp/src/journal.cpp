#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
void JournalLog::capture(const Registry &registry) {
    snapshots_.push_back(registry.exportState());
}

bool JournalLog::hasSnapshots() const {
    return !snapshots_.empty();
}

i64 JournalLog::rollback(Registry &registry, i64 steps) {
    if (!hasSnapshots() || steps <= 0 || steps > depth()) throw EngineError("RANGE");
    Snapshot restored;
    for (i64 count = 0; count < steps; ++count) {
        restored = snapshots_.back();
        snapshots_.pop_back();
    }
    registry.importState(restored);
    totalRollbacks_ += steps;
    return steps;
}
}  // namespace engine
