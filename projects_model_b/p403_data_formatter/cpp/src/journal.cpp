#include "common.hpp"
using namespace std;
using namespace engine;

void engine::journalRecord(Dataset &dataset, const string &operation) {
    Snapshot snapshot;
    snapshot.rows = copyRows(dataset.rows);
    snapshot.version = dataset.version;
    snapshot.operation = operation;
    dataset.history.push_back(std::move(snapshot));
    while (dataset.history.size() > MAX_SNAPSHOTS) dataset.history.pop_front();
}

i64 engine::journalRollback(Dataset &dataset, i64 steps) {
    if (steps < 0 || static_cast<size_t>(steps) > MAX_SNAPSHOTS) fail("ARG");
    if (static_cast<size_t>(steps) > dataset.history.size()) fail("RANGE");
    if (steps == 0) return dataset.version;
    size_t target = dataset.history.size() - static_cast<size_t>(steps);
    Snapshot snapshot = dataset.history[target];
    dataset.rows = snapshot.rows;
    dataset.version = snapshot.version;
    dataset.history.erase(dataset.history.begin() + static_cast<ptrdiff_t>(target),
                          dataset.history.end());
    return dataset.version;
}
