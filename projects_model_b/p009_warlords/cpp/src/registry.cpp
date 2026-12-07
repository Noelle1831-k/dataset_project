#include "common.hpp"
using namespace std;
using namespace engine;

Warlord* Registry::find(i64 ident) {
  for (Warlord& entity : items) {
    if (entity.ident == ident) {
      return &entity;
    }
  }
  return nullptr;
}

const Warlord* Registry::find(i64 ident) const {
  for (const Warlord& entity : items) {
    if (entity.ident == ident) {
      return &entity;
    }
  }
  return nullptr;
}

bool Registry::add(const Warlord& entity) {
  if (hasCapacity() == false || find(entity.ident) != nullptr) {
    return false;
  }
  items.push_back(entity);
  return true;
}

bool Registry::remove(i64 ident) {
  const auto endpoint = remove_if(
      items.begin(), items.end(),
      [ident](const Warlord& entity) { return entity.ident == ident; });
  if (endpoint == items.end()) {
    return false;
  }
  items.erase(endpoint, items.end());
  return true;
}

bool Registry::replace(const Warlord& entity) {
  Warlord* existing = find(entity.ident);
  if (existing == nullptr) {
    return false;
  }
  *existing = entity;
  return true;
}

vector<Warlord> Registry::all() const {
  return items;
}

vector<Warlord> Registry::active() const {
  vector<Warlord> result;
  for (const Warlord& entity : items) {
    if (entity.active) {
      result.push_back(entity);
    }
  }
  return result;
}

int Registry::count() const {
  return static_cast<int>(items.size());
}

int Registry::activeCount() const {
  int total = 0;
  for (const Warlord& entity : items) {
    if (entity.active) {
      total += 1;
    }
  }
  return total;
}

bool Registry::hasCapacity() const {
  return static_cast<int>(items.size()) < kCapacity;
}
