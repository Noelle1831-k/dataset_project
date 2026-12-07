#include "common.hpp"

using namespace std;

namespace engine {

Registry::Registry() : dist_total(0), mins_total(0), budget_total(0) {}

size_t Registry::size() const {
  return items.size();
}

bool Registry::has(i64 id) const {
  return items.find(id) != items.end();
}

const Trip *Registry::get(i64 id) const {
  unordered_map<i64, Trip>::const_iterator found = items.find(id);
  if (found == items.end()) {
    return NULL;
  }
  return &found->second;
}

void Registry::uncount(const Trip &trip) {
  dist_total -= trip.dist;
  mins_total -= trip.mins;
  budget_total -= trip.budget;
}

void Registry::add(const Trip &trip) {
  items[trip.id] = trip;
  dist_total += trip.dist;
  mins_total += trip.mins;
  budget_total += trip.budget;
}

void Registry::replace(const Trip &trip) {
  unordered_map<i64, Trip>::iterator found = items.find(trip.id);
  if (found != items.end()) {
    uncount(found->second);
  }
  items[trip.id] = trip;
  dist_total += trip.dist;
  mins_total += trip.mins;
  budget_total += trip.budget;
}

bool Registry::drop(i64 id, Trip &evicted) {
  unordered_map<i64, Trip>::iterator found = items.find(id);
  if (found == items.end()) {
    return false;
  }
  evicted = found->second;
  uncount(evicted);
  items.erase(found);
  return true;
}

vector<Trip> Registry::ordered(bool descending) const {
  vector<i64> keys;
  keys.reserve(items.size());
  for (unordered_map<i64, Trip>::const_iterator it = items.begin(); it != items.end(); ++it) {
    keys.push_back(it->first);
  }
  sort(keys.begin(), keys.end());
  if (descending) {
    reverse(keys.begin(), keys.end());
  }
  vector<Trip> out;
  out.reserve(keys.size());
  for (size_t i = 0; i < keys.size(); ++i) {
    out.push_back(items.find(keys[i])->second);
  }
  return out;
}

i64 Registry::closed_budget() const {
  i64 total = 0;
  for (unordered_map<i64, Trip>::const_iterator it = items.begin(); it != items.end(); ++it) {
    if (it->second.status == kClosed) {
      total += it->second.budget;
    }
  }
  return total;
}

}  // namespace engine
