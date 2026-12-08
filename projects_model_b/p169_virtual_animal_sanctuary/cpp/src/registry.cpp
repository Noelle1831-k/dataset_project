#include "common.hpp"

using namespace std;

namespace engine {

bool Repository::add(const Animal& animal) {
  if (table.count(animal.ident) != 0) {
    return false;
  }
  table[animal.ident] = animal;
  order.push_back(animal.ident);
  ++active;
  ++occupancy[animal.habitat];
  return true;
}

Animal* Repository::get(const string& ident) {
  auto it = table.find(ident);
  return it == table.end() ? nullptr : &it->second;
}

const Animal* Repository::get(const string& ident) const {
  auto it = table.find(ident);
  return it == table.end() ? nullptr : &it->second;
}

bool Repository::known(const string& ident) const {
  return table.count(ident) != 0;
}

vector<Animal> Repository::all() const {
  vector<Animal> result;
  for (const string& ident : order) {
    auto it = table.find(ident);
    if (it != table.end()) {
      result.push_back(it->second);
    }
  }
  return result;
}

i64 Repository::occupancy_of(const string& habitat) const {
  auto it = occupancy.find(habitat);
  return it == occupancy.end() ? 0 : it->second;
}

bool Repository::mark_released(Animal& animal) {
  if (animal.status != "active") {
    return false;
  }
  animal.status = "released";
  --active;
  ++released;
  --occupancy[animal.habitat];
  return true;
}

Snapshot Repository::snapshot() const {
  Snapshot snap;
  snap.table = table;
  snap.order = order;
  snap.occupancy = occupancy;
  snap.active = active;
  snap.released = released;
  return snap;
}

void Repository::restore(const Snapshot& snap) {
  table = snap.table;
  order = snap.order;
  occupancy = snap.occupancy;
  active = snap.active;
  released = snap.released;
}

i64 Repository::size() const {
  return static_cast<i64>(table.size());
}

}  // namespace engine
