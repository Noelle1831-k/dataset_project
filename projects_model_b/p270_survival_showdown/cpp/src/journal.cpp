#include "common.hpp"

using namespace std;

namespace engine {

void Journal::clear() {
    snapshots.clear();
}

string Journal::record(const Snapshot &state) {
    if (static_cast<int>(snapshots.size()) >= MAX_SNAPSHOTS) {
        return "CAP";
    }
    snapshots.push_back(state);
    return "";
}

int Journal::depth() const {
    return static_cast<int>(snapshots.size());
}

bool Journal::can_rollback(int steps) const {
    return steps >= 1 && steps < static_cast<int>(snapshots.size());
}

bool Journal::rollback(int steps, Snapshot &state) {
    if (!can_rollback(steps)) {
        return false;
    }
    int index = static_cast<int>(snapshots.size()) - 1 - steps;
    state = snapshots[index];
    snapshots.resize(static_cast<size_t>(index + 1));
    return true;
}

}  // namespace engine
