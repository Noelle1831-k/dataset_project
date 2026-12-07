#include "common.hpp"
using namespace std;
using namespace engine;

void engine::captureSnapshot(Journal &journal, const Registry &registry) {
    journal.snapshots.push_back(snapshotRegistry(registry));
}

bool engine::replayRollback(Journal &journal, Registry &registry, i64 steps) {
    if (steps <= 0 || journal.snapshots.size() < static_cast<size_t>(steps)) {
        return false;
    }
    const size_t count = static_cast<size_t>(steps);
    const size_t offset = journal.snapshots.size() - count;
    const Snapshot state = journal.snapshots[offset];
    restoreRegistry(registry, state);
    journal.snapshots.erase(journal.snapshots.begin() + offset,
                            journal.snapshots.end());
    return true;
}

size_t engine::journalDepth(const Journal &journal) {
    return journal.snapshots.size();
}
