#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    entries.clear();
}

void Journal::record(const Registry& registry) {
    entries.push_back(registry.snapshot());
}

i64 Journal::depth() const {
    return static_cast<i64>(entries.size());
}

bool Journal::rollback(Registry& registry, i64 steps) {
    if (steps <= 0 || steps >= static_cast<i64>(entries.size())) {
        return false;
    }
    size_t index = entries.size() - 1 - static_cast<size_t>(steps);
    registry.restore(entries[index]);
    for (i64 step = 0; step < steps; step += 1) {
        entries.pop_back();
    }
    return true;
}
