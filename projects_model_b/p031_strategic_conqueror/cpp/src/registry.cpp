#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset(int regions) {
  items_.clear();
  for (const Territory &territory : make_world(regions)) {
    items_.emplace(territory.tid, territory);
  }
}

Territory *Registry::get(int tid) {
  auto found = items_.find(tid);
  return found == items_.end() ? nullptr : &found->second;
}

const Territory *Registry::get(int tid) const {
  auto found = items_.find(tid);
  return found == items_.end() ? nullptr : &found->second;
}

vector<Territory> Registry::all() const {
  vector<Territory> rows;
  for (const auto &entry : items_) rows.push_back(entry.second);
  return rows;
}

vector<Territory> Registry::owned() const {
  vector<Territory> rows;
  for (const auto &entry : items_) {
    if (entry.second.owner == 1) rows.push_back(entry.second);
  }
  return rows;
}

int Registry::count() const { return static_cast<int>(items_.size()); }

int Registry::owned_count() const {
  int total = 0;
  for (const auto &entry : items_) {
    if (entry.second.owner == 1) total += 1;
  }
  return total;
}

i64 Registry::total_value(int owner) const {
  i64 total = 0;
  for (const auto &entry : items_) {
    if (owner < 0 || entry.second.owner == owner) total += entry.second.value;
  }
  return total;
}

i64 Registry::total_power(int owner) const {
  i64 total = 0;
  for (const auto &entry : items_) {
    if (owner < 0 || entry.second.owner == owner) total += territory_power(entry.second);
  }
  return total;
}

vector<Territory> Registry::snapshot() const {
  return all();
}

void Registry::restore(const vector<Territory> &frame) {
  items_.clear();
  for (const Territory &territory : frame) {
    items_.emplace(territory.tid, territory);
  }
}
