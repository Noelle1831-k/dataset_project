#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const Registry &registry) {
    if (snapshots_.size() >= static_cast<size_t>(MAX_SNAPSHOTS)) {
        snapshots_.erase(snapshots_.begin());
    }
    snapshots_.push_back(registry.snapshot());
}

bool JournalLog::rollback(Registry &registry, i64 &restored_version) {
    if (snapshots_.empty()) {
        return false;
    }
    Snapshot snapshot = snapshots_.back();
    snapshots_.pop_back();
    registry.restore(snapshot);
    restored_version = registry.version();
    return true;
}

size_t JournalLog::depth() const {
    return snapshots_.size();
}

} // namespace engine
