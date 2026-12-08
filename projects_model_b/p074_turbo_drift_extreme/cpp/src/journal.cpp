#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit == 0 ? 1 : limit) {}

void Journal::record(const string& kind, const string& id, const Driver* driver) {
  JournalEntry entry;
  entry.kind = kind;
  entry.id = id;
  entry.existed = driver != nullptr;
  if (driver != nullptr) entry.before = *driver;
  entries_.push_back(entry);
  if (entries_.size() > limit_) entries_.pop_front();
}

bool Journal::pop(JournalEntry& output) {
  if (entries_.empty()) return false;
  output = entries_.back();
  entries_.pop_back();
  return true;
}

size_t Journal::depth() const {
  return entries_.size();
}

string Journal::describeTop() const {
  if (entries_.empty()) return "NONE";
  return entries_.back().kind;
}
