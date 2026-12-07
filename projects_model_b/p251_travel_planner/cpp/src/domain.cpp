#include "common.hpp"

namespace engine {

namespace {

const i64 RATE_CENTS[MODE_COUNT] = {90, 55, 35, 120};
const i64 FEE_CENTS[MODE_COUNT] = {200, 300, 100, 1500};
const i64 PACE_CENTI[MODE_COUNT] = {120, 45, 160, 15};
const i64 FIXED_MIN[MODE_COUNT] = {10, 25, 15, 90};
const i64 COMFORT_BP[MODE_COUNT] = {6000, 9000, 5000, 7000};
const char *MODE_NAMES[MODE_COUNT] = {"car", "rail", "bus", "air"};

i64 traffic_percent(i64 distance) {
    return (distance * 7 + 11) % 25;
}

bool road_bound(Mode mode) {
    return mode == Mode::Car || mode == Mode::Bus;
}

}  // namespace

const char *mode_name(Mode mode) {
    return MODE_NAMES[static_cast<int>(mode)];
}

i64 compute_cost(Mode mode, i64 distance) {
    int index = static_cast<int>(mode);
    i64 base = distance * RATE_CENTS[index] + FEE_CENTS[index];
    if (road_bound(mode)) {
        base += base * traffic_percent(distance) / 100;
    }
    return base;
}

i64 compute_minutes(Mode mode, i64 distance) {
    int index = static_cast<int>(mode);
    i64 base = distance * PACE_CENTI[index] / 100 + FIXED_MIN[index];
    if (road_bound(mode)) {
        base += base * traffic_percent(distance) / 100;
    }
    return base;
}

i64 compute_score(const Route &route, i64 cost, i64 minutes) {
    i64 cost_term = 0;
    if (route.budget > 0) {
        i64 ratio = cost * 450 / route.budget;
        cost_term = std::min<i64>(450, ratio);
    }
    i64 time_term = std::min<i64>(300, minutes / 4);
    i64 comfort_term = (10000 - COMFORT_BP[static_cast<int>(route.mode)]) / 40;
    i64 pref_term = route.priority / 5 - 10;
    i64 score = 1000 - cost_term - time_term - comfort_term + pref_term;
    if (score < 0) {
        score = 0;
    }
    if (score > 1000) {
        score = 1000;
    }
    return score;
}

void refresh(Route &route) {
    route.cost = compute_cost(route.mode, route.distance);
    route.minutes = compute_minutes(route.mode, route.distance);
    route.score = compute_score(route, route.cost, route.minutes);
    bool over = route.budget > 0 && route.cost > route.budget;
    route.over = over ? 1 : 0;
}

Route build_route(const std::string &id, const std::string &origin,
                  const std::string &dest, Mode mode, i64 distance,
                  i64 budget, i64 priority) {
    if (origin == dest) {
        fail("RANGE");
    }
    if (distance < 0 || distance > MAX_DISTANCE) {
        fail("RANGE");
    }
    if (budget < 0 || budget > MAX_BUDGET) {
        fail("RANGE");
    }
    if (priority < 0 || priority > MAX_PRIORITY) {
        fail("RANGE");
    }
    Route route;
    route.id = id;
    route.origin = origin;
    route.dest = dest;
    route.mode = mode;
    route.distance = distance;
    route.budget = budget;
    route.priority = priority;
    route.cost = 0;
    route.minutes = 0;
    route.score = 0;
    route.over = 0;
    refresh(route);
    return route;
}

std::string describe(const Route &route) {
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "id=%s mode=%s cost=%lld time=%lld score=%lld over=%lld",
                  route.id.c_str(), mode_name(route.mode),
                  static_cast<long long>(route.cost),
                  static_cast<long long>(route.minutes),
                  static_cast<long long>(route.score),
                  static_cast<long long>(route.over));
    return std::string(buffer);
}

}  // namespace engine
