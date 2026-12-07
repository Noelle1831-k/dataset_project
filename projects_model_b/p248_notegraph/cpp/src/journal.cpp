#include "common.hpp"

using namespace std;
using namespace engine;

static const size_t MAX_SNAPSHOTS = 1200;

void JournalLog::remember(const Registry &snapshot) {
  snapshots_.push_back(snapshot);
  if (snapshots_.size() > MAX_SNAPSHOTS) {
    snapshots_.erase(snapshots_.begin());
  }
}

int JournalLog::available() const {
  return static_cast<int>(snapshots_.size());
}

int JournalLog::rollback(Registry &registry, int steps) {
  if (steps < 1 || steps > available()) {
    throw CliError(Status::BadArg);
  }
  int target = available() - steps;
  registry.restore(snapshots_[static_cast<size_t>(target)]);
  snapshots_.erase(snapshots_.begin() + target, snapshots_.end());
  return target;
}
