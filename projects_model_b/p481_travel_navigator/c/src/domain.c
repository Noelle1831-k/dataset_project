#include "common.h"

static const char *const DOMAIN_MODES[5] = {
    "WALK", "BUS", "METRO", "TAXI", "BIKE"
};

bool dom_valid_mode(const char *mode) {
    if (mode == NULL) {
        return false;
    }
    for (int index = 0; index < 5; ++index) {
        if (strcmp(mode, DOMAIN_MODES[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_field_limits(const char *field, int64_t *low, int64_t *high) {
    if (strcmp(field, "minutes") == 0) {
        *low = 1;
        *high = 1440;
        return true;
    }
    if (strcmp(field, "km") == 0) {
        *low = 1;
        *high = 10000;
        return true;
    }
    if (strcmp(field, "cost") == 0) {
        *low = 0;
        *high = 100000;
        return true;
    }
    if (strcmp(field, "safety") == 0) {
        *low = 0;
        *high = 100;
        return true;
    }
    return false;
}

bool dom_build(Route *route, const char *id, const char *src,
               const char *dst, const char *mode, int64_t minutes,
               int64_t km, int64_t cost, int64_t safety,
               StatusCode *status) {
    *status = ST_OK;
    if (strcmp(src, dst) == 0) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (!dom_valid_mode(mode)) {
        *status = ST_BAD_MODE;
        return false;
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!dom_field_limits("minutes", &low, &high) ||
        minutes < low || minutes > high) {
        *status = ST_BOUNDS;
        return false;
    }
    if (!dom_field_limits("km", &low, &high) || km < low || km > high) {
        *status = ST_BOUNDS;
        return false;
    }
    if (!dom_field_limits("cost", &low, &high) || cost < low ||
        cost > high) {
        *status = ST_BOUNDS;
        return false;
    }
    if (!dom_field_limits("safety", &low, &high) || safety < low ||
        safety > high) {
        *status = ST_BOUNDS;
        return false;
    }
    strcpy(route->id, id);
    strcpy(route->src, src);
    strcpy(route->dst, dst);
    strcpy(route->mode, mode);
    route->minutes = minutes;
    route->km = km;
    route->cost = cost;
    route->safety = safety;
    return true;
}

bool dom_replace_number(Route *route, const char *field, int64_t value,
                        StatusCode *status) {
    *status = ST_OK;
    int64_t low = 0;
    int64_t high = 0;
    if (!dom_field_limits(field, &low, &high)) {
        *status = ST_FIELD;
        return false;
    }
    if (value < low || value > high) {
        *status = ST_BOUNDS;
        return false;
    }
    if (strcmp(field, "minutes") == 0) {
        route->minutes = value;
    } else if (strcmp(field, "km") == 0) {
        route->km = value;
    } else if (strcmp(field, "cost") == 0) {
        route->cost = value;
    } else {
        route->safety = value;
    }
    return true;
}

bool dom_replace_mode(Route *route, const char *mode, StatusCode *status) {
    *status = ST_OK;
    if (!dom_valid_mode(mode)) {
        *status = ST_BAD_MODE;
        return false;
    }
    strcpy(route->mode, mode);
    return true;
}
