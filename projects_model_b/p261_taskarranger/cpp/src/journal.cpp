#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::capture(const Repository &repository) {
    snapshots_.push_back(repository.snapshot());
}

i64 Journal::depth() const {
    return static_cast<i64>(snapshots_.size());
}

bool Journal::canRollback(i64 steps) const {
    return steps >= 1 && steps <= 64 && steps <= depth();
}

const vector<Task> &Journal::selectTarget(i64 steps) const {
    if (!canRollback(steps)) {
        throw CliError("NO_HISTORY");
    }
    return snapshots_[snapshots_.size() - static_cast<size_t>(steps)];
}

i64 Journal::rollback(Repository &repository, i64 steps) {
    vector<Task> target = selectTarget(steps);
    size_t keep = snapshots_.size() - static_cast<size_t>(steps);
    snapshots_.erase(snapshots_.begin() + static_cast<long>(keep), snapshots_.end());
    repository.restore(target);
    return static_cast<i64>(target.size());
}
