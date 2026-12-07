#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::record(const Registry &registry) {
    if (snapshots_.size() >= limit_) snapshots_.erase(snapshots_.begin());
    snapshots_.push_back(registry.snapshot());
}

size_t Journal::depth() const {
    return snapshots_.size();
}

Status Journal::rollback(Registry &registry, i64 steps, vector<string> &out) {
    if (steps < 1 || static_cast<size_t>(steps) > snapshots_.size()) return Status::Range;
    size_t index = snapshots_.size() - static_cast<size_t>(steps);
    registry.restore(snapshots_[index]);
    snapshots_.erase(snapshots_.begin() + static_cast<long>(index), snapshots_.end());
    Counts totals = registry.counts();
    out.push_back("OK ROLLBACK steps=" + to_string(steps) + " employees=" + to_string(totals.employees) +
                  " tasks=" + to_string(totals.tasks) + " depth=" + to_string(snapshots_.size()));
    return Status::Ok;
}
