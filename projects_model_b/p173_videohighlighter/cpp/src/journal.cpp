#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Registry &registry) {
    Registry snapshot = registry.clone();
    snapshots.push_back(snapshot);
}

int Journal::depth() const {
    return static_cast<int>(snapshots.size());
}

bool Journal::rollback(int steps, Registry &restored) {
    const int available = depth();
    if (available < 1) {
        return false;
    }
    if (steps < 1 || steps > available) {
        return false;
    }
    const size_t position = snapshots.size() - static_cast<size_t>(steps);
    restored = snapshots[position];
    snapshots.erase(snapshots.begin() + static_cast<std::ptrdiff_t>(position),
                    snapshots.end());
    return true;
}
