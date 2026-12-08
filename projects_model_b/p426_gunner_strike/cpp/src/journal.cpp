#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() {
    snapshots.clear();
    rollbacks = 0;
}

void Journal::record(const RunState &state, const vector<Enemy> &enemies) {
    Snapshot snapshot;
    snapshot.state = state;
    snapshot.enemies = enemies;
    snapshots.push_back(std::move(snapshot));
}

bool Journal::undo(Snapshot &out) {
    if (snapshots.empty()) return false;
    ++rollbacks;
    out = std::move(snapshots.back());
    snapshots.pop_back();
    return true;
}

size_t Journal::depth() const { return snapshots.size(); }
