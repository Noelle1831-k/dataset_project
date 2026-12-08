#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::reset() {
    entries_.clear();
}

int Journal::count() const {
    return static_cast<int>(entries_.size());
}

void Journal::record(const Registry &registry) {
    if (entries_.size() >= 256) {
        entries_.pop_front();
    }
    entries_.push_back(registry);
}

bool Journal::rollback(Registry &registry, int steps) {
    if (steps < 1 || steps > count()) {
        return false;
    }
    size_t offset = entries_.size() - static_cast<size_t>(steps);
    Registry snapshot = entries_[offset];
    registry.restore(snapshot);
    entries_.erase(entries_.begin() + static_cast<long>(offset), entries_.end());
    return true;
}
