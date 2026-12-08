#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const vector<Task> &state) {
    snapshots.push_back(state);
}

size_t Journal::size() const {
    return snapshots.size();
}

bool Journal::can_rollback(i64 amount) const {
    if (amount < 1) {
        return false;
    }
    return static_cast<size_t>(amount) <= snapshots.size();
}

bool Journal::rollback(i64 amount, vector<Task> &state) {
    if (amount < 1 || static_cast<size_t>(amount) > snapshots.size()) {
        return false;
    }
    const size_t index = snapshots.size() - static_cast<size_t>(amount);
    state = snapshots[index];
    snapshots.erase(snapshots.begin() + static_cast<long>(index), snapshots.end());
    return true;
}
