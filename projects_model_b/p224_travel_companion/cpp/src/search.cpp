#include "common.hpp"

using namespace std;

namespace engine {

bool srch_rank_less(const Trip &left, const Trip &right) {
  if (left.score != right.score) {
    return left.score > right.score;
  }
  if (left.dist != right.dist) {
    return left.dist > right.dist;
  }
  return left.id < right.id;
}

bool srch_pick_low(const Trip &candidate, const Trip &held) {
  return srch_rank_less(candidate, held);
}

namespace {

bool matches(const Trip &trip, bool has_route, const string &route, bool has_min, i64 low,
             bool has_max, i64 high, bool has_status, const string &status) {
  if (has_route && trip.route != route) {
    return false;
  }
  if (has_status && trip.status != status) {
    return false;
  }
  if (has_min && trip.score < low) {
    return false;
  }
  if (has_max && trip.score > high) {
    return false;
  }
  return true;
}

}  // namespace

vector<Trip> srch_filter(const Registry &reg, bool has_route, const string &route, bool has_min,
                        i64 low, bool has_max, i64 high, bool has_status, const string &status,
                        bool descending) {
  vector<Trip> found;
  const vector<Trip> pool = reg.ordered(descending);
  for (size_t i = 0; i < pool.size(); ++i) {
    if (matches(pool[i], has_route, route, has_min, low, has_max, high, has_status, status)) {
      found.push_back(pool[i]);
    }
  }
  return found;
}

vector<Trip> srch_topk(const Registry &reg, i64 k, bool has_route, const string &route,
                      bool has_status, const string &status) {
  if (k <= 0) {
    return vector<Trip>();
  }
  vector<Trip> pool = srch_filter(reg, has_route, route, false, 0, false, 0, has_status, status,
                                  false);
  sort(pool.begin(), pool.end(), srch_rank_less);
  const size_t limit = static_cast<size_t>(k);
  if (pool.size() > limit) {
    pool.resize(limit);
  }
  return pool;
}

}  // namespace engine
