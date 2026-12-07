#include "common.h"

static const int64_t RATE_CENTS[MODE_COUNT] = {90, 55, 35, 120};
static const int64_t FEE_CENTS[MODE_COUNT] = {200, 300, 100, 1500};
static const int64_t PACE_CENTI[MODE_COUNT] = {120, 45, 160, 15};
static const int64_t FIXED_MIN[MODE_COUNT] = {10, 25, 15, 90};
static const int64_t COMFORT_BP[MODE_COUNT] = {6000, 9000, 5000, 7000};
static const char *MODE_NAMES[MODE_COUNT] = {"car", "rail", "bus", "air"};

static int64_t traffic_percent(int64_t distance) {
    return (distance * 7 + 11) % 25;
}

static bool road_bound(Mode mode) {
    return mode == MODE_CAR || mode == MODE_BUS;
}

const char *dom_mode_name(Mode mode) {
    return MODE_NAMES[(int)mode];
}

int64_t dom_cost(Mode mode, int64_t distance) {
    int64_t base = distance * RATE_CENTS[(int)mode] + FEE_CENTS[(int)mode];
    if (road_bound(mode)) {
        base += base * traffic_percent(distance) / 100;
    }
    return base;
}

int64_t dom_minutes(Mode mode, int64_t distance) {
    int64_t base = distance * PACE_CENTI[(int)mode] / 100 + FIXED_MIN[(int)mode];
    if (road_bound(mode)) {
        base += base * traffic_percent(distance) / 100;
    }
    return base;
}

int64_t dom_score(const Route *route, int64_t cost, int64_t minutes) {
    int64_t cost_term = 0;
    int64_t time_term;
    int64_t comfort_term;
    int64_t pref_term;
    int64_t score;
    if (route->budget > 0) {
        int64_t ratio = cost * 450 / route->budget;
        cost_term = ratio < 450 ? ratio : 450;
    }
    time_term = minutes / 4;
    if (time_term > 300) {
        time_term = 300;
    }
    comfort_term = (10000 - COMFORT_BP[(int)route->mode]) / 40;
    pref_term = route->priority / 5 - 10;
    score = 1000 - cost_term - time_term - comfort_term + pref_term;
    if (score < 0) {
        score = 0;
    }
    if (score > 1000) {
        score = 1000;
    }
    return score;
}

void dom_refresh(Route *route) {
    route->cost = dom_cost(route->mode, route->distance);
    route->minutes = dom_minutes(route->mode, route->distance);
    route->score = dom_score(route, route->cost, route->minutes);
    route->over = (route->budget > 0 && route->cost > route->budget) ? 1 : 0;
}

StatusCode dom_build(const char *id, const char *origin, const char *dest, Mode mode,
                     int64_t distance, int64_t budget, int64_t priority, Route *out) {
    if (strcmp(origin, dest) == 0) {
        return ST_RANGE;
    }
    if (distance < 0 || distance > 20000) {
        return ST_RANGE;
    }
    if (budget < 0 || budget > 10000000) {
        return ST_RANGE;
    }
    if (priority < 0 || priority > 100) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof *out);
    strcpy(out->id, id);
    strcpy(out->origin, origin);
    strcpy(out->dest, dest);
    out->mode = mode;
    out->distance = distance;
    out->budget = budget;
    out->priority = priority;
    dom_refresh(out);
    return ST_OK;
}

void dom_describe(const Route *route, char *buf, size_t cap) {
    snprintf(buf, cap, "id=%s mode=%s cost=%" PRId64 " time=%" PRId64
             " score=%" PRId64 " over=%" PRId64,
             route->id, dom_mode_name(route->mode), route->cost, route->minutes,
             route->score, route->over);
}

void dom_item(const Route *route, char *buf, size_t cap) {
    snprintf(buf, cap, "id=%s mode=%s cost=%" PRId64 " time=%" PRId64
             " score=%" PRId64, route->id, dom_mode_name(route->mode),
             route->cost, route->minutes, route->score);
}
