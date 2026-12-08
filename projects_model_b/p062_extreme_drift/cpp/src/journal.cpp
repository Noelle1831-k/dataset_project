#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t capacity) : capacity_(capacity) {}

void JournalLog::record(const string &kind, const Snapshot &pre) {
  JournalEntry entry;
  entry.kind = kind;
  entry.pre_state = pre;
  entries_.push_back(entry);
  if (entries_.size() > capacity_) {
    entries_.pop_front();
  }
}

size_t JournalLog::depth() const {
  return entries_.size();
}

string JournalLog::last_kind() const {
  if (entries_.empty()) {
    return "NONE";
  }
  return entries_.back().kind;
}

pair<size_t, Snapshot> JournalLog::rollback(i64 steps) {
  if (entries_.empty()) {
    throw LexError(Status::Empty);
  }
  size_t actual = static_cast<size_t>(steps);
  if (actual > entries_.size()) {
    actual = entries_.size();
  }
  Snapshot target = entries_.back().pre_state;
  for (size_t index = 0; index < actual; index += 1) {
    target = entries_.back().pre_state;
    entries_.pop_back();
  }
  return {actual, target};
}
