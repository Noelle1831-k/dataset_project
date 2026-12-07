#include "common.hpp"

namespace engine {
using namespace std;

i64 JournalLog::depth() const {
    return static_cast<i64>(snapshots_.size());
}

void JournalLog::record(const Registry &registry) {
    if (snapshots_.size() >= 1000) {
        snapshots_.pop_front();
    }
    snapshots_.push_back(registry.snapshot());
}

i64 JournalLog::rollback(Registry &registry, i64 steps) {
    i64 applied = 0;
    map<string, Document> target;
    bool has_target = false;
    while (applied < steps && !snapshots_.empty()) {
        target = snapshots_.back();
        snapshots_.pop_back();
        applied += 1;
        has_target = true;
    }
    if (has_target) {
        registry.restore(target);
    }
    return applied;
}
}
