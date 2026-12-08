#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::reset(const Snapshot &snapshot) {
  snapshots_.clear();
  snapshots_.push_back(snapshot);
}

void Journal::record(const Snapshot &snapshot) {
  snapshots_.push_back(snapshot);
}

size_t Journal::historySize() const {
  return snapshots_.size();
}

size_t Journal::version() const {
  size_t count = historySize();
  return count == 0 ? 0 : count - 1;
}

bool Journal::canRollback(i64 steps) const {
  return steps >= 0 && static_cast<size_t>(steps) <= version();
}

bool Journal::rollback(i64 steps, Snapshot &out) {
  if (!canRollback(steps)) return false;
  size_t target = historySize() - 1 - static_cast<size_t>(steps);
  out = snapshots_[target];
  snapshots_.resize(target + 1);
  return true;
}
