#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

size_t Journal::depth() const {
    return snapshots_.size();
}

bool Journal::rollback(Registry &registry, i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > snapshots_.size()) {
        return false;
    }
    vector<Book> snapshot;
    for (i64 count = 0; count < steps; count += 1) {
        snapshot = snapshots_.back();
        snapshots_.pop_back();
    }
    registry.restore(snapshot);
    return true;
}

void Journal::clear() {
    snapshots_.clear();
}
}  // namespace engine
