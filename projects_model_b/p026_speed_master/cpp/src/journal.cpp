#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::capture(const Snapshot &state) {
  snapshots_.push_back(state);
  while (snapshots_.size() > capacity_) {
    snapshots_.pop_front();
  }
}

size_t JournalLog::depth() const {
  return snapshots_.size();
}

Snapshot JournalLog::target(size_t steps) const {
  return snapshots_[snapshots_.size() - steps];
}

size_t JournalLog::rewind(size_t steps) {
  for (size_t index = 0; index < steps; ++index) {
    snapshots_.pop_back();
  }
  return snapshots_.size();
}
