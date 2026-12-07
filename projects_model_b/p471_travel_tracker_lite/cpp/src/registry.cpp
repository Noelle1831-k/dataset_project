#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Trip &trip) {
  if (trips.count(trip.tripId) != 0) {
    return false;
  }
  trips.emplace(trip.tripId, trip);
  return true;
}

void Registry::put(const Trip &trip) { trips[trip.tripId] = trip; }

bool Registry::has(const string &id) const { return trips.count(id) != 0; }

Trip *Registry::find(const string &id) {
  auto it = trips.find(id);
  return it == trips.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &id) { return trips.erase(id) > 0; }

vector<Trip> Registry::all() const {
  vector<Trip> rows;
  rows.reserve(trips.size());
  for (const auto &entry : trips) {
    rows.push_back(entry.second);
  }
  return rows;
}

size_t Registry::size() const { return trips.size(); }

i64 Registry::countMode(const string &mode) const {
  i64 total = 0;
  for (const auto &entry : trips) {
    if (entry.second.mode == mode) {
      ++total;
    }
  }
  return total;
}

pair<i64, i64> Registry::totals() const {
  i64 days = 0;
  i64 budget = 0;
  for (const auto &entry : trips) {
    days += entry.second.days;
    budget += entry.second.budget;
  }
  return {days, budget};
}
