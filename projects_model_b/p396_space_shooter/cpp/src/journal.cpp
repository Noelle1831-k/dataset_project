#include "common.hpp"

namespace engine {
void Journal::clear() {
    entries.clear();
}

void Journal::record(const Snapshot& snap) {
    if (entries.size() >= capacity) entries.pop_front();
    entries.push_back(snap);
}

bool Journal::rollback(Registry& registry, i64 steps) {
    if (steps < 1 || static_cast<std::size_t>(steps) > entries.size()) return false;
    Snapshot chosen;
    for (i64 count = 0; count < steps; ++count) {
        chosen = entries.back();
        entries.pop_back();
    }
    registry.restore(chosen);
    return true;
}

std::size_t Journal::depth() const {
    return entries.size();
}
}  // namespace engine
