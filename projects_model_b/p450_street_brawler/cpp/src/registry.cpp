#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset() { items.clear(); }

bool Registry::add(const Fighter &fighter) {
  if (find(fighter.id) != nullptr) return false;
  items.push_back(fighter);
  return true;
}

Fighter *Registry::find(const string &id) {
  for (Fighter &fighter : items) if (fighter.id == id) return &fighter;
  return nullptr;
}

const Fighter *Registry::find(const string &id) const {
  for (const Fighter &fighter : items) if (fighter.id == id) return &fighter;
  return nullptr;
}

vector<Fighter> Registry::all() const {
  vector<Fighter> ordered = items;
  sort(ordered.begin(), ordered.end(), [](const Fighter &left, const Fighter &right) {
    return left.id < right.id;
  });
  return ordered;
}

size_t Registry::count() const { return items.size(); }

vector<Fighter> Registry::snapshot() const {
  vector<Fighter> copy;
  for (const Fighter &fighter : all()) copy.push_back(fighter.clone());
  return copy;
}

void Registry::restore(const vector<Fighter> &fighters) {
  items.clear();
  for (const Fighter &fighter : fighters) items.push_back(fighter.clone());
  sort(items.begin(), items.end(), [](const Fighter &left, const Fighter &right) {
    return left.id < right.id;
  });
}

size_t Registry::activeCount() const {
  size_t total = 0;
  for (const Fighter &fighter : items) if (fighter.status == kActive) total += 1;
  return total;
}
