#include "common.hpp"

namespace engine {

Journal::Journal(std::size_t capacity) : capacity_(capacity) {}

std::size_t Journal::size() const {
  return entries_.size();
}

void Journal::record(const std::string& label, const Snapshot& snapshot) {
  Entry entry;
  entry.label = label;
  entry.snapshot = snapshot;
  entries_.push_back(entry);
  if (entries_.size() > capacity_) {
    entries_.pop_front();
  }
}

int Journal::revert(Registry& repo, i64 count, bool& empty) {
  if (entries_.empty()) {
    empty = true;
    return 0;
  }
  empty = false;
  int reverted = 0;
  while (reverted < count && !entries_.empty()) {
    repo.restore(entries_.back().snapshot);
    entries_.pop_back();
    reverted += 1;
  }
  return reverted;
}

std::string Journal::last_label() const {
  if (entries_.empty()) {
    return std::string();
  }
  return entries_.back().label;
}

}  // namespace engine
