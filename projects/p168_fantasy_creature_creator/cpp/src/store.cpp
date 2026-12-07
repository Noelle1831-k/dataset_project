#include "app.hpp"

Creature::Creature() {
  color = 0;
  pattern = 0;
  cost = 0;
  power = 0;
  agility = 0;
  charm = 0;
  total = 0;
  for (int i = 0; i < 4; ++i) {
    quality[i] = 0;
  }
}

HistoryEntry::HistoryEntry() {
  slot = 0;
  oldQuality = 0;
  oldCost = 0;
}

World::World() {
  initialized = false;
  capacity = 0;
  budget = 0;
  totalCost = 0;
}

void World::reset(int cap, int bud) {
  initialized = true;
  capacity = cap;
  budget = bud;
  totalCost = 0;
  items.clear();
  history.clear();
  items.reserve((size_t)cap);
}

Creature *World::find(const string &cid) {
  for (size_t i = 0; i < items.size(); ++i) {
    if (items[i].cid == cid) {
      return &items[i];
    }
  }
  return NULL;
}

bool World::insert(const Creature &creature) {
  if (find(creature.cid) != NULL) {
    return false;
  }
  items.push_back(creature);
  totalCost += creature.cost;
  return true;
}

bool World::remove(const string &cid, Creature &out) {
  for (size_t i = 0; i < items.size(); ++i) {
    if (items[i].cid == cid) {
      out = items[i];
      totalCost -= out.cost;
      items.erase(items.begin() + (long)i);
      return true;
    }
  }
  return false;
}

size_t World::count() const {
  return items.size();
}

int World::freeBudget() const {
  return budget - totalCost;
}

bool World::isFull() const {
  return (int)items.size() >= capacity;
}

vector<Creature *> World::allCreatures() {
  vector<Creature *> out;
  for (size_t i = 0; i < items.size(); ++i) {
    out.push_back(&items[i]);
  }
  sort(out.begin(), out.end(), [](Creature *left, Creature *right) {
    return left->cid < right->cid;
  });
  return out;
}

int World::sumOf(const string &metric) {
  int total = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    if (metric == "power") {
      total += items[i].power;
    } else if (metric == "agility") {
      total += items[i].agility;
    } else if (metric == "charm") {
      total += items[i].charm;
    } else if (metric == "cost") {
      total += items[i].cost;
    } else {
      total += items[i].total;
    }
  }
  return total;
}
