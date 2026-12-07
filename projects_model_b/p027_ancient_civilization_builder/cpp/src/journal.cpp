#include "common.hpp"

namespace engine {
using namespace std;

namespace {
constexpr size_t kJournalLimit = 4096;
}

void Journal::clear() {
  entries_.clear();
}

void Journal::record(const string &label, const State &state, const vector<Structure> &items) {
  Snapshot snap;
  snap.label = label;
  snap.state = state;
  snap.items = items;
  entries_.push_back(snap);
  while (entries_.size() > kJournalLimit) {
    entries_.pop_front();
  }
}

void Journal::dropLast() {
  if (!entries_.empty()) {
    entries_.pop_back();
  }
}

size_t Journal::depth() const {
  return entries_.size();
}

Journal::Snapshot Journal::rollback(int count) {
  if (count < 1) {
    throw CommandError("ARG");
  }
  if (static_cast<size_t>(count) > entries_.size()) {
    throw CommandError("EMPTY");
  }
  size_t index = entries_.size() - static_cast<size_t>(count);
  Snapshot snap = entries_[index];
  entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
  return snap;
}

}  // namespace engine
