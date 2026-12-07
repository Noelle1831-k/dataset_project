#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
  items.clear();
  index.clear();
  next_id = 1;
}

Entry* Registry::add(i64 value) {
  if (items.size() >= MAX_ENTRIES || value < VALUE_MIN || value > VALUE_MAX) {
    return nullptr;
  }
  Entry entity{next_id, value};
  index.emplace(entity.ident, items.size());
  items.push_back(entity);
  next_id += 1;
  return &items.back();
}

bool Registry::find(i64 ident, Entry& out) const {
  const auto found = index.find(ident);
  if (found == index.end()) {
    return false;
  }
  out = items[found->second];
  return true;
}

size_t Registry::count() const {
  return items.size();
}

i64 Registry::total() const {
  i64 sum = 0;
  for (const Entry& entry : items) {
    sum += entry.value;
  }
  return sum;
}

i64 Registry::value_count(i64 wanted) const {
  i64 matched = 0;
  for (const Entry& entry : items) {
    if (entry.value == wanted) {
      matched += 1;
    }
  }
  return matched;
}

Snapshot Registry::snapshot(i64 pass_count, const string& action) const {
  Snapshot snap;
  snap.entries = items;
  snap.next_id = next_id;
  snap.passes = pass_count;
  snap.action = action;
  return snap;
}

void Registry::restore(const Snapshot& snapshot) {
  clear();
  for (const Entry& source : snapshot.entries) {
    Entry entity{source.ident, source.value};
    index.emplace(entity.ident, items.size());
    items.push_back(entity);
  }
  next_id = snapshot.next_id;
}

vector<i64> Registry::values() const {
  vector<i64> result;
  result.reserve(items.size());
  for (const Entry& entry : items) {
    result.push_back(entry.value);
  }
  return result;
}
