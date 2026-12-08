#include "common.hpp"

namespace engine {
using namespace std;

void Journal::record(const string &ident, const string &op, const Snapshot &snap) {
  counter_ += 1;
  vector<JournalEntry> &stack = stacks_[ident];
  JournalEntry entry;
  entry.seq = counter_;
  entry.op = op;
  entry.snap = snap;
  stack.push_back(entry);
  while (stack.size() > kJournalLimit) {
    stack.erase(stack.begin());
  }
}

bool Journal::pop(const string &ident, JournalEntry &out) {
  auto it = stacks_.find(ident);
  if (it == stacks_.end() || it->second.empty()) {
    return false;
  }
  out = it->second.back();
  it->second.pop_back();
  return true;
}

i64 Journal::size(const string &ident) const {
  auto it = stacks_.find(ident);
  if (it == stacks_.end()) {
    return 0;
  }
  return static_cast<i64>(it->second.size());
}

vector<JournalEntry> Journal::listing(const string &ident) const {
  vector<JournalEntry> out;
  auto it = stacks_.find(ident);
  if (it == stacks_.end()) {
    return out;
  }
  for (size_t index = 0; index < it->second.size(); ++index) {
    JournalEntry entry;
    entry.seq = it->second[index].seq;
    entry.op = it->second[index].op;
    out.push_back(entry);
  }
  return out;
}

}  // namespace engine
