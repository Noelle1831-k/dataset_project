#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::capture(const vector<ThreatRecord> &records) {
    snapshots.push_back(records);
    mutations += 1;
}

size_t Journal::depth() const {
    return snapshots.size();
}

Status Journal::rollback(Registry &registry, i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(snapshots.size())) {
        return Status::Range;
    }
    const size_t keep = snapshots.size() - static_cast<size_t>(steps);
    vector<ThreatRecord> target = snapshots[keep];
    registry.restore(target);
    snapshots.resize(keep);
    rollbacks += 1;
    restored += steps;
    return Status::Ok;
}
