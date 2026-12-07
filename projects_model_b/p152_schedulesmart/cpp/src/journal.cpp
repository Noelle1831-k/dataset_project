#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal() : snapshots_(1) {}

void Journal::record(const vector<Task> &tasks) {
    snapshots_.push_back(clone_tasks(tasks));
}

bool Journal::rollback(i64 steps, vector<Task> &restored) {
    if (steps < 1 || static_cast<size_t>(steps) >= snapshots_.size()) {
        return false;
    }
    size_t target = snapshots_.size() - 1 - static_cast<size_t>(steps);
    restored = clone_tasks(snapshots_[target]);
    snapshots_.erase(snapshots_.begin() + static_cast<long>(target) + 1,
                     snapshots_.end());
    return true;
}

size_t Journal::depth() const {
    return snapshots_.size() - 1;
}
