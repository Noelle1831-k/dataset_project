#include "common.h"

static const char *const STATUS_LIST[] = { "ACTIVE", "PAUSED", "CLOSED" };

static int64_t cap_bps(int64_t raw) {
    return raw > MAX_BPS ? MAX_BPS : raw;
}

const char *const *dom_statuses(int *out_count) {
    if (out_count != NULL) {
        *out_count = 3;
    }
    return STATUS_LIST;
}

bool dom_status_ok(const char *status) {
    int i;
    for (i = 0; i < 3; i++) {
        if (strcmp(STATUS_LIST[i], status) == 0) {
            return true;
        }
    }
    return false;
}

int64_t dom_speed_bps(int64_t dist, int64_t mins) {
    if (mins <= 0) {
        return MAX_BPS;
    }
    return cap_bps((dist * 600000LL) / mins);
}

int64_t dom_value_bps(int64_t dist, int64_t budget) {
    if (budget <= 0) {
        return 0;
    }
    return cap_bps((dist * 100000LL) / budget);
}

int64_t dom_score(int64_t dist, int64_t mins, int64_t budget) {
    int64_t fast = dom_speed_bps(dist, mins);
    int64_t worth = dom_value_bps(dist, budget);
    return cap_bps((fast * 3 + worth * 2) / 5);
}

StatusCode dom_check(int64_t dist, int64_t mins, int64_t budget, char *err) {
    if (dist < 1 || dist > MAX_DIST) {
        lex_copy(err, ERR_CAP, "BAD_DIST");
        return ST_BAD_ARG;
    }
    if (mins < 0 || mins > MAX_MINS) {
        lex_copy(err, ERR_CAP, "BAD_MINS");
        return ST_BAD_ARG;
    }
    if (budget < 0 || budget > MAX_BUDGET) {
        lex_copy(err, ERR_CAP, "BAD_BUDGET");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_build(int64_t id, const char *name, const char *route, int64_t dist, int64_t mins,
                     int64_t budget, const char *status, Trip *out, char *err) {
    StatusCode range;
    if (id <= 0) {
        lex_copy(err, ERR_CAP, "BAD_ID");
        return ST_BAD_ARG;
    }
    if (!dom_status_ok(status)) {
        lex_copy(err, ERR_CAP, "BAD_ENUM");
        return ST_BAD_ARG;
    }
    range = dom_check(dist, mins, budget, err);
    if (range != ST_OK) {
        return range;
    }
    memset(out, 0, sizeof(Trip));
    out->id = id;
    lex_copy(out->name, sizeof(out->name), name);
    lex_copy(out->route, sizeof(out->route), route);
    out->dist = dist;
    out->mins = mins;
    out->budget = budget;
    out->score = dom_score(dist, mins, budget);
    lex_copy(out->status, sizeof(out->status), status);
    return ST_OK;
}

StatusCode dom_transition(const char *current, const char *target, char *out, size_t cap,
                          char *err) {
    if (strcmp(current, "CLOSED") == 0) {
        lex_copy(err, ERR_CAP, "CLOSED");
        return ST_BAD_ARG;
    }
    lex_copy(out, cap, target);
    return ST_OK;
}

bool dom_open(const Trip *trip) {
    return strcmp(trip->status, "CLOSED") != 0;
}
