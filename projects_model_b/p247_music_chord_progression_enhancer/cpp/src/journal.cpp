#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::reset(const vector<Chord> &initial) {
    snapshots.clear();
    snapshots.push_back(initial);
}

void Journal::commit(const vector<Chord> &state) {
    snapshots.push_back(state);
}

size_t Journal::depth() const {
    return snapshots.empty() ? 0 : snapshots.size() - 1;
}

bool Journal::rollback(Registry &registry, int steps, int &countAfter) {
    int target = static_cast<int>(snapshots.size()) - 1 - steps;
    if (target < 0) {
        return false;
    }
    vector<Chord> state = snapshots[static_cast<size_t>(target)];
    snapshots.erase(snapshots.begin() + target + 1, snapshots.end());
    registry.restore(state);
    countAfter = registry.count();
    return true;
}
