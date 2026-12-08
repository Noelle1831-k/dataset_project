#include "common.hpp"

using namespace std;

namespace engine {

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const vector<EntityRow>& rows) {
  entries_.push_back(rows);
  while (entries_.size() > limit_) {
    entries_.pop_front();
  }
}

size_t JournalLog::available() const {
  return entries_.size();
}

bool JournalLog::rollback(i64 steps, vector<EntityRow>& out) {
  if (steps <= 0 || static_cast<size_t>(steps) > entries_.size()) {
    return false;
  }
  size_t offset = entries_.size() - static_cast<size_t>(steps);
  out = entries_[offset];
  for (i64 count = 0; count < steps; ++count) {
    entries_.pop_back();
  }
  return true;
}

void JournalLog::clear() {
  entries_.clear();
}

}  // namespace engine
