#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::remember(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

size_t Journal::available() const {
    return snapshots_.size();
}

void Journal::rollback(Registry &registry, i64 count) {
    const size_t amount = static_cast<size_t>(count);
    if (amount == 0 || amount > snapshots_.size()) {
        throw CommandError{ErrorCode::NoHistory};
    }
    const size_t first = snapshots_.size() - amount;
    Snapshot target = snapshots_[first];
    snapshots_.resize(first);
    registry.restore(target);
}

void Journal::clear() {
    snapshots_.clear();
}
