#include "common.hpp"

namespace engine {
Journal::Journal() : snapshots(1), labels(1, "INIT") {}

i64 Journal::revision() const {
  return static_cast<i64>(snapshots.size()) - 1;
}

i64 Journal::record(const Registry& registry, const std::string& label) {
  snapshots.push_back(registry.snapshot());
  labels.push_back(label);
  return revision();
}

i64 Journal::rollback(Registry& registry, i64 steps) {
  if (steps < 1) throw ProtocolError("RANGE");
  const i64 target = revision() - steps;
  if (target < 0) throw ProtocolError("RANGE");
  registry.restore(snapshots[static_cast<size_t>(target)]);
  snapshots.resize(static_cast<size_t>(target) + 1);
  labels.resize(static_cast<size_t>(target) + 1);
  return target;
}

std::string Journal::last_label() const { return labels.back(); }
}  // namespace engine
