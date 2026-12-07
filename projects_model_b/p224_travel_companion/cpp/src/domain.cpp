#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> kStatusList = {kActive, kPaused, kClosed};

i64 cap_bps(i64 raw) {
  return raw > kMaxBps ? kMaxBps : raw;
}

}  // namespace

Trip::Trip() : id(0), dist(0), mins(0), budget(0), score(0), status(kActive) {}

const vector<string> &dom_statuses() {
  return kStatusList;
}

i64 dom_speed_bps(i64 dist, i64 mins) {
  if (mins <= 0) {
    return kMaxBps;
  }
  const i64 raw = (dist * 600000) / mins;
  return cap_bps(raw);
}

i64 dom_value_bps(i64 dist, i64 budget) {
  if (budget <= 0) {
    return 0;
  }
  const i64 raw = (dist * 100000) / budget;
  return cap_bps(raw);
}

i64 dom_score(i64 dist, i64 mins, i64 budget) {
  const i64 fast = dom_speed_bps(dist, mins);
  const i64 worth = dom_value_bps(dist, budget);
  const i64 blended = (fast * 3 + worth * 2) / 5;
  return cap_bps(blended);
}

StatusCode dom_check(i64 dist, i64 mins, i64 budget, string &err) {
  if (dist < 1 || dist > kMaxDist) {
    err = "BAD_DIST";
    return ST_BAD_ARG;
  }
  if (mins < 0 || mins > kMaxMins) {
    err = "BAD_MINS";
    return ST_BAD_ARG;
  }
  if (budget < 0 || budget > kMaxBudget) {
    err = "BAD_BUDGET";
    return ST_BAD_ARG;
  }
  return ST_OK;
}

StatusCode dom_build(i64 id, const string &name, const string &route, i64 dist, i64 mins,
                     i64 budget, const string &status, Trip &out, string &err) {
  if (id <= 0) {
    err = "BAD_ID";
    return ST_BAD_ARG;
  }
  bool known = false;
  for (size_t i = 0; i < kStatusList.size(); ++i) {
    if (kStatusList[i] == status) {
      known = true;
      break;
    }
  }
  if (!known) {
    err = "BAD_ENUM";
    return ST_BAD_ARG;
  }
  const StatusCode range = dom_check(dist, mins, budget, err);
  if (range != ST_OK) {
    return range;
  }
  out = Trip();
  out.id = id;
  out.name = name;
  out.route = route;
  out.dist = dist;
  out.mins = mins;
  out.budget = budget;
  out.status = status;
  out.score = dom_score(dist, mins, budget);
  return ST_OK;
}

StatusCode dom_transition(const string &current, const string &target, string &out,
                          string &err) {
  if (current == kClosed) {
    err = "CLOSED";
    return ST_BAD_ARG;
  }
  if (current == target) {
    out = target;
    return ST_OK;
  }
  out = target;
  return ST_OK;
}

bool dom_open(const Trip &trip) {
  return trip.status != kClosed;
}

}  // namespace engine
