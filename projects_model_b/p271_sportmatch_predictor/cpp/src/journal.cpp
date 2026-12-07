#include "common.hpp"

namespace engine {
using namespace std;

Journal::Journal(const Registry &base) {
  snapshots.push_back(base.snapshot());
}

size_t Journal::depth() const {
  return snapshots.size() - 1;
}

void Journal::record(const Registry &registry) {
  snapshots.push_back(registry.snapshot());
  if (snapshots.size() > MAX_SNAPSHOTS) {
    snapshots.erase(snapshots.begin() + 1);
  }
}

bool Journal::rollback(Registry &registry, i64 steps, i64 &restored) {
  if (steps < 1 || static_cast<size_t>(steps) > depth()) {
    return false;
  }
  const size_t target = snapshots.size() - 1 - static_cast<size_t>(steps);
  restored = static_cast<i64>(registry.restore(snapshots[target]));
  snapshots.resize(target + 1);
  return true;
}

}  // namespace engine
