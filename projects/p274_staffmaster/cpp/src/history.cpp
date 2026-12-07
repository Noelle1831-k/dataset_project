#include "app.hpp"

using namespace std;

History::History() : limit(64) {}

Snapshot History::makeSnapshot(const State &state, const string &label) {
    Snapshot snapshot;
    snapshot.capacity = state.capacity;
    snapshot.budget = state.budget;
    snapshot.week = state.week;
    snapshot.label = label;
    snapshot.employees = state.employees;
    return snapshot;
}

void History::push(const Snapshot &snapshot) {
    snapshots.push_back(snapshot);
    if (static_cast<int>(snapshots.size()) > limit) {
        snapshots.erase(snapshots.begin());
    }
}

string History::restore(State &state) {
    if (snapshots.empty()) {
        throw CommandError("EMPTY");
    }
    Snapshot snapshot = snapshots.back();
    snapshots.pop_back();
    state.capacity = snapshot.capacity;
    state.budget = snapshot.budget;
    state.week = snapshot.week;
    state.ready = true;
    state.employees = snapshot.employees;
    return snapshot.label;
}

void History::reset() {
    snapshots.clear();
}
