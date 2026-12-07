#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

int Registry::count() const {
  return static_cast<int>(items.size());
}

bool Registry::contains(const string& cid) const {
  return items.find(cid) != items.end();
}

DanceClass* Registry::find(const string& cid) {
  auto slot = items.find(cid);
  return slot == items.end() ? nullptr : &slot->second;
}

bool Registry::insert(const DanceClass& item) {
  if (contains(item.cid)) {
    return false;
  }
  items[item.cid] = item;
  return true;
}

bool Registry::remove(const string& cid, DanceClass& out) {
  auto slot = items.find(cid);
  if (slot == items.end()) {
    return false;
  }
  out = slot->second;
  items.erase(slot);
  return true;
}

vector<DanceClass> Registry::ordered() const {
  vector<DanceClass> rows;
  rows.reserve(items.size());
  for (const auto& entry : items) {
    rows.push_back(entry.second);
  }
  sort(rows.begin(), rows.end(),
       [](const DanceClass& left, const DanceClass& right) { return left.cid < right.cid; });
  return rows;
}

map<string, DanceClass> Registry::snapshot() const {
  map<string, DanceClass> snap;
  for (const auto& entry : items) {
    snap[entry.first] = entry.second;
  }
  return snap;
}

void Registry::restore(const map<string, DanceClass>& snap) {
  items.clear();
  for (const auto& entry : snap) {
    items[entry.first] = entry.second;
  }
}
}  // namespace engine
