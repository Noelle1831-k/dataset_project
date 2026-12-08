#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const Snapshot& snapshot) {
  if (snapshots.size() >= limit) {
    snapshots.pop_front();
  }
  snapshots.push_back(snapshot);
}

i64 Journal::depth() const {
  return static_cast<i64>(snapshots.size());
}

Status Journal::replay(Repository& registry, i64 steps) {
  if (steps < 1 || steps > depth()) {
    return Status::Empty;
  }
  i64 remaining = steps;
  while (remaining > 0) {
    registry.restore(snapshots.back());
    snapshots.pop_back();
    ++replays;
    --remaining;
  }
  return Status::Ok;
}

}  // namespace engine
