#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Registry &registry) {
    Entry entry;
    entry.revision = revision;
    entry.state = registry.snapshot();
    entries_.push_back(entry);
    ++revision;
}

int Journal::depth() const {
    return static_cast<int>(entries_.size());
}

bool Journal::can_rollback(int steps) const {
    return steps >= 1 && steps <= depth();
}

Snapshot Journal::rollback(int steps, int &popped) {
    Snapshot state;
    popped = 0;
    if (!can_rollback(steps)) {
        return state;
    }
    for (int index = 0; index < steps; ++index) {
        Entry entry = entries_.back();
        entries_.pop_back();
        revision = entry.revision;
        state = entry.state;
        ++popped;
    }
    return state;
}
