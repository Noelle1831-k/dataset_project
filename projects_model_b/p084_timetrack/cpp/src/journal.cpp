#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(Registry::Snapshot snapshot) {
    snapshots_.push_back(std::move(snapshot));
}

size_t Journal::depth() const {
    return snapshots_.size();
}

size_t Journal::rollback(size_t steps, Registry &registry) {
    size_t applied = min(steps, snapshots_.size());
    for (size_t index = 0; index < applied; ++index) {
        Registry::Snapshot snapshot = std::move(snapshots_.back());
        snapshots_.pop_back();
        registry.restore(snapshot);
    }
    return applied;
}

void Journal::clear() {
    snapshots_.clear();
}
