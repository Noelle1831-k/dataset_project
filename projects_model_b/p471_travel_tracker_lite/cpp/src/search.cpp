#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::matches(const Trip &trip, const FilterSpec &spec) {
  if (spec.hasMode && trip.mode != spec.mode) {
    return false;
  }
  if (spec.hasMinDays && trip.days < spec.minDays) {
    return false;
  }
  if (spec.hasMaxDays && trip.days > spec.maxDays) {
    return false;
  }
  if (spec.hasMinScore && trip.score < spec.minScore) {
    return false;
  }
  return true;
}

vector<Trip> engine::select(const Registry &registry, const FilterSpec &spec,
                            const string &sortKey, bool descending, i64 limit) {
  vector<Trip> rows;
  for (const Trip &trip : registry.all()) {
    if (matches(trip, spec)) {
      rows.push_back(trip);
    }
  }
  sort(rows.begin(), rows.end(), [&](const Trip &left, const Trip &right) {
    i64 delta = 0;
    if (sortKey == "days") {
      delta = left.days - right.days;
    } else if (sortKey == "budget") {
      delta = left.budget - right.budget;
    } else if (sortKey == "score") {
      delta = left.score - right.score;
    } else if (left.tripId != right.tripId) {
      return descending ? left.tripId > right.tripId : left.tripId < right.tripId;
    }
    if (delta != 0) {
      return descending ? delta > 0 : delta < 0;
    }
    return left.tripId < right.tripId;
  });
  if (limit >= 0 && static_cast<size_t>(limit) < rows.size()) {
    rows.resize(static_cast<size_t>(limit));
  }
  return rows;
}

vector<Trip> engine::leaderboard(const Registry &registry, i64 top) {
  vector<Trip> rows = registry.all();
  sort(rows.begin(), rows.end(), [](const Trip &left, const Trip &right) {
    if (left.score != right.score) {
      return left.score > right.score;
    }
    return left.tripId < right.tripId;
  });
  if (static_cast<size_t>(top) < rows.size()) {
    rows.resize(static_cast<size_t>(top));
  }
  return rows;
}
