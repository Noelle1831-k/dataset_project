#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::has(i64 pid) const {
  return items.find(pid) != items.end();
}

void Registry::add(const Province& province) {
  if (has(province.pid)) {
    throw DomainError("EXISTS");
  }
  items[province.pid] = province;
}

Province& Registry::require(i64 pid) {
  auto found = items.find(pid);
  if (found == items.end()) {
    throw DomainError("NOT_FOUND");
  }
  return found->second;
}

vector<Province> Registry::ordered() const {
  vector<Province> provinces;
  for (const auto& entry : items) {
    provinces.push_back(entry.second);
  }
  return provinces;
}

vector<Province> Registry::capture() const {
  vector<Province> snapshot;
  for (const Province& province : ordered()) {
    snapshot.push_back(province.clone());
  }
  return snapshot;
}

void Registry::restore(const vector<Province>& snapshot) {
  items.clear();
  for (const Province& province : snapshot) {
    items[province.pid] = province.clone();
  }
}

array<array<i64, 2>, 3> Registry::ownerRollup() const {
  array<array<i64, 2>, 3> rows{};
  for (const Province& province : ordered()) {
    rows[province.owner][0] += 1;
    rows[province.owner][1] += province.garrison;
  }
  return rows;
}

Totals Registry::totals() const {
  Totals total;
  for (const Province& province : ordered()) {
    total.garrison += province.garrison;
    total.resource += province.resource;
    total.tech += province.tech;
  }
  return total;
}
