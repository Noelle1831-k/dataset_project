#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const Registry& registry) {
    snapshots.push_back(registry.clone());
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    if (steps > static_cast<i64>(snapshots.size())) {
        throw ProtocolError{"ROLLBACK_RANGE"};
    }
    if (steps == 0) {
        return 0;
    }
    const size_t index = snapshots.size() - static_cast<size_t>(steps);
    registry.restore(snapshots[index]);
    snapshots.resize(index);
    return steps;
}

size_t JournalLog::depth() const {
    return snapshots.size();
}
