#include "common.hpp"

using namespace std;
using namespace engine;

bool Journal::record(const Entry &entry) {
    if (entries_.size() >= limit_) {
        return false;
    }
    entries_.push_back(entry);
    return true;
}

i64 Journal::available() const {
    return static_cast<i64>(entries_.size());
}

bool Journal::drop_last(i64 n) {
    if (n <= 0 || n > available()) {
        return false;
    }
    for (i64 step = 0; step < n; ++step) {
        entries_.pop_back();
    }
    return true;
}

i64 Journal::replay(Registry &registry, Applier applier) {
    registry.reset();
    i64 applied = 0;
    for (const Entry &entry : entries_) {
        applier(registry, entry);
        applied += 1;
    }
    return applied;
}
