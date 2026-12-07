#include "common.hpp"

using namespace std;
using namespace engine;

Snapshot engine::snap(const Account &value) {
  Snapshot before;
  before.existed = true;
  before.account = value;
  return before;
}

Snapshot engine::snap(const Budget &value) {
  Snapshot before;
  before.existed = true;
  before.budget = value;
  return before;
}

Snapshot engine::snap(const Entry &value) {
  Snapshot before;
  before.existed = true;
  before.entry = value;
  return before;
}

Snapshot engine::snap(const Goal &value) {
  Snapshot before;
  before.existed = true;
  before.goal = value;
  return before;
}

Snapshot engine::absent() {
  return Snapshot{};
}

void Journal::record(const string &collection, const string &key, const Snapshot &before) {
  Record item;
  item.collection = collection;
  item.key = key;
  item.before = before;
  records_.push_back(item);
}

i64 Journal::depth() const {
  return static_cast<i64>(records_.size());
}

i64 Journal::rollback(i64 requested, Registry &registry) {
  i64 undone = 0;
  while (undone < requested && !records_.empty()) {
    Record last = records_.back();
    records_.pop_back();
    registry.restore(last);
    undone += 1;
  }
  return undone;
}
