#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Driver& driver) {
  drivers_[driver.ident] = driver;
}

bool Registry::has(const string& ident) const {
  return drivers_.find(ident) != drivers_.end();
}

Driver* Registry::find(const string& ident) {
  auto it = drivers_.find(ident);
  return it == drivers_.end() ? nullptr : &it->second;
}

bool Registry::remove(const string& ident) {
  return drivers_.erase(ident) > 0;
}

void Registry::restore(const Driver& driver) {
  drivers_[driver.ident] = driver;
}

vector<Driver> Registry::allDrivers() const {
  vector<Driver> result;
  for (const auto& item : drivers_) result.push_back(item.second);
  return result;
}

size_t Registry::count() const {
  return drivers_.size();
}

i64 Registry::totalRuns() const {
  i64 total = 0;
  for (const auto& item : drivers_) total += item.second.runs;
  return total;
}
