#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Registry &registry) {
    if (static_cast<int>(entries.size()) >= MAX_SNAPSHOTS) {
        entries.erase(entries.begin());
    }
    entries.push_back(registry);
}

int Journal::depth() const {
    return static_cast<int>(entries.size());
}

int Journal::rollback(int steps, Registry &registry) {
    const int available = depth();
    if (steps < 0 || steps > available) {
        throw CommandError(Status::Empty);
    }
    const size_t start = static_cast<size_t>(available - steps);
    const Registry snapshot = entries[start];
    entries.erase(entries.begin() + static_cast<long>(start), entries.end());
    registry = snapshot;
    return static_cast<int>(entries.size());
}
