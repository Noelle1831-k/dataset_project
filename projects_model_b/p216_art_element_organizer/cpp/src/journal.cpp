#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Registry& registry) {
    snapshots.push_back(registry.snapshot());
}

bool Journal::rollback(int count, map<string, Element>& state) {
    if (count < 1 || static_cast<size_t>(count) > snapshots.size()) return false;
    const size_t keep = snapshots.size() - static_cast<size_t>(count);
    if (keep == 0) {
        state.clear();
    } else {
        state = snapshots[keep - 1];
    }
    snapshots.resize(keep);
    return true;
}

size_t Journal::depth() const {
    return snapshots.size();
}
