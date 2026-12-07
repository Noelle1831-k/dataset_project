#include "common.hpp"

using namespace std;

namespace engine {
void Journal::record(const Registry &registry, const string &) {
    entries.push_back(registry.snapshot());
    if (entries.size() > CAPACITY) {
        entries.pop_front();
    }
}

int Journal::depth() const {
    return static_cast<int>(entries.size());
}

int Journal::rollback(Registry &registry, int steps) {
    if (steps < 1 || steps > depth()) {
        return -1;
    }
    const size_t target = entries.size() - static_cast<size_t>(steps);
    registry.restore(entries[target]);
    entries.resize(target);
    return steps;
}
} // namespace engine
