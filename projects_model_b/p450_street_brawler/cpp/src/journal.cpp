#include "common.hpp"
using namespace std;
using namespace engine;

int Journal::reset(const Snapshot &snapshot) {
  snapshots_.clear();
  snapshots_.push_back(snapshot);
  return 0;
}

int Journal::commit(const Snapshot &snapshot) {
  if (static_cast<int>(snapshots_.size()) >= kMaxSnapshots) {
    snapshots_.erase(snapshots_.begin() + 1);
  }
  snapshots_.push_back(snapshot);
  return static_cast<int>(snapshots_.size()) - 1;
}

bool Journal::undo(int steps, Snapshot &restored) {
  int target = static_cast<int>(snapshots_.size()) - 1 - steps;
  if (target < 0) return false;
  restored = snapshots_[static_cast<size_t>(target)];
  snapshots_.resize(static_cast<size_t>(target + 1));
  return true;
}

int Journal::revision() const { return static_cast<int>(snapshots_.size()) - 1; }

size_t Journal::count() const { return snapshots_.size(); }
