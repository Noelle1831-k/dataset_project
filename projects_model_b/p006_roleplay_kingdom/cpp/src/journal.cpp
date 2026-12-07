#include "common.hpp"
using namespace std;
using namespace engine;

void engine::jrnCapture(Journal& journal, const Registry& registry, i64 turns) {
    if (static_cast<int>(journal.snapshots.size()) >= journal.limit) {
        journal.snapshots.pop_front();
    }
    Snapshot snapshot = regSnapshot(registry);
    snapshot.turns = turns;
    journal.snapshots.push_back(snapshot);
}

Status engine::jrnRollback(Journal& journal, Registry& registry, i64 steps, i64& turns) {
    if (steps < 1 || steps > static_cast<i64>(journal.snapshots.size())) {
        return Status::RollbackRange;
    }
    for (i64 i = 0; i < steps; ++i) {
        Snapshot snapshot = journal.snapshots.back();
        journal.snapshots.pop_back();
        regRestore(registry, snapshot);
        turns = snapshot.turns;
    }
    return Status::Ok;
}
