#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(const string &initial) {
    snapshots.push_back(initial);
}

i64 Journal::revision() const {
    return static_cast<i64>(snapshots.size()) - 1;
}

i64 Journal::record(const string &snapshot, const string &event) {
    snapshots.push_back(snapshot);
    events.push_back(event);
    return revision();
}

pair<string, i64> Journal::rollback(i64 steps) {
    i64 depth = revision();
    if (depth == 0) throw EngineError(Status::Empty);
    if (steps > depth) throw EngineError(Status::Range);
    i64 target = depth - steps;
    string snapshot = snapshots[static_cast<size_t>(target)];
    snapshots.resize(static_cast<size_t>(target + 1));
    events.resize(static_cast<size_t>(target));
    return make_pair(snapshot, target);
}
