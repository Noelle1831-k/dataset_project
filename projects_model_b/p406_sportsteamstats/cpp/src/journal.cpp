#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::capture(const map<string, Team>& snapshot) {
  entries_.push_back(snapshot);
}

size_t JournalLog::depth() const {
  return entries_.size();
}

bool JournalLog::empty() const {
  return entries_.empty();
}

bool JournalLog::canRollback(i64 steps) const {
  return steps > 0 && !empty() && static_cast<size_t>(steps) <= entries_.size();
}

map<string, Team> JournalLog::unwind(i64 steps) {
  const size_t start = entries_.size() - static_cast<size_t>(steps);
  map<string, Team> snapshot = entries_[start];
  entries_.erase(entries_.begin() + static_cast<ptrdiff_t>(start), entries_.end());
  return snapshot;
}
