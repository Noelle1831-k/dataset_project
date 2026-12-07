#include "common.hpp"

using namespace std;
using namespace engine;

size_t JournalLog::depth() const {
  return entries_.size();
}

bool JournalLog::empty() const {
  return entries_.empty();
}

void JournalLog::capture(const string &label, const Registry &registry) {
  entries_.push_back(Entry{label, registry.snapshot()});
}

size_t JournalLog::rollback(i64 steps, Registry &registry) {
  if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
    throw ArgError("JOURNAL");
  }
  size_t width = static_cast<size_t>(steps);
  size_t start = entries_.size() - width;
  registry.restore(entries_[start].state);
  entries_.erase(entries_.begin() + static_cast<long>(start), entries_.end());
  return width;
}
