#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::capacity() const {
    return JOURNAL_CAPACITY;
}

size_t Journal::size() const {
    return snapshots.size();
}

void Journal::record(const Registry &registry) {
    if (snapshots.size() >= JOURNAL_CAPACITY) {
        snapshots.pop_front();
    }
    snapshots.push_back(registry);
}

bool Journal::rollback(size_t steps, Registry &registry) {
    if (steps < 1 || steps > snapshots.size()) {
        return false;
    }
    auto target = snapshots.end() - static_cast<ptrdiff_t>(steps);
    Registry saved = *target;
    snapshots.erase(target, snapshots.end());
    registry = saved;
    return true;
}
