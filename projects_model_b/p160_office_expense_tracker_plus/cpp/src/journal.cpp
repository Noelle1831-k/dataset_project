#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
    if (snapshots_.size() > 4096) {
        snapshots_.pop_front();
    }
}

int JournalLog::rollback(Registry &registry, int steps) {
    if (steps <= 0 || snapshots_.empty()) {
        return 0;
    }
    int actual = min(steps, static_cast<int>(snapshots_.size()));
    for (int index = 0; index < actual; ++index) {
        registry.restore(snapshots_.back());
        snapshots_.pop_back();
    }
    return actual;
}

size_t JournalLog::depth() const {
    return snapshots_.size();
}
