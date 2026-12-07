#include "common.hpp"
using namespace std;
using namespace engine;

static const size_t MAX_HISTORY = 1000;

void Journal::record(const Registry& registry) {
  snapshots.push_back(registry.capture());
  if (snapshots.size() > MAX_HISTORY) {
    snapshots.pop_front();
  }
}

i64 Journal::rollback(Registry& registry, i64 steps) {
  if (steps < 0 || steps > static_cast<i64>(snapshots.size())) {
    throw DomainError("RANGE");
  }
  for (i64 index = 0; index < steps; ++index) {
    registry.restore(snapshots.back());
    snapshots.pop_back();
  }
  return static_cast<i64>(snapshots.size());
}

size_t Journal::depth() const {
  return snapshots.size();
}
