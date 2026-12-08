#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::clear() { items.clear(); index.clear(); }

Facility *Registry::get(const string &fid) {
  auto found = index.find(fid);
  return found == index.end() ? nullptr : &items[found->second];
}

Facility *Registry::add(const Facility &facility) {
  items.push_back(facility);
  index[facility.fid] = items.size() - 1;
  return &items.back();
}

Facility *Registry::update(const string &fid, i64 appeal, i64 capacity) {
  Facility *facility = get(fid);
  if (facility == nullptr) return nullptr;
  facility->appeal = appeal; facility->capacity = capacity;
  return facility;
}

bool Registry::remove(const string &fid) {
  auto found = index.find(fid);
  if (found == index.end()) return false;
  items.erase(items.begin() + static_cast<long>(found->second));
  index.clear();
  for (const Facility &item : items) index[item.fid] = index.size();
  return true;
}

const vector<Facility> &Registry::all() const { return items; }

void Registry::restore(const vector<Facility> &facilities) {
  clear();
  for (const Facility &item : facilities) add(item);
}

size_t Registry::count() const { return items.size(); }
