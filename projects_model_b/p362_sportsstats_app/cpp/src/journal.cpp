#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::history() const {
    return snapshots.size();
}

void Journal::capture(const Registry &registry) {
    snapshots.push_back(registry.snapshot());
}

size_t Journal::rewind(Registry &registry, i64 steps) {
    if (steps < 0 || static_cast<size_t>(steps) > snapshots.size()) {
        throw Error{Status::Rollback, "steps=" + to_string(steps)};
    }
    const size_t target = snapshots.size() - static_cast<size_t>(steps);
    if (steps > 0) {
        registry.restore(snapshots[target]);
    }
    snapshots.erase(snapshots.begin() + static_cast<long>(target), snapshots.end());
    return snapshots.size();
}
