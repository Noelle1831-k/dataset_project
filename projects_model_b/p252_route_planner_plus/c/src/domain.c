#include "common.h"

int dom_parse_mode(const char *raw, char *out) {
    if (raw == NULL || (strlen(raw) != 3 && strlen(raw) != 4)) {
        return cli_fail("BAD_ARGS");
    }
    size_t length = strlen(raw);
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)raw[index]);
    }
    out[length] = '\0';
    if (strcmp(out, "WALK") != 0 && strcmp(out, "BUS") != 0 &&
        strcmp(out, "CAR") != 0) {
        return cli_fail("BAD_ARGS");
    }
    return 0;
}

int dom_build(const char *rid, const char *mode, int64_t distance,
              int64_t traffic, int64_t cost, Route *out) {
    if (distance < 1 || distance > 10000000LL || traffic < 0 ||
        traffic > 100 || cost < 0 || cost > 1000000000LL) {
        return cli_fail("BAD_ARGS");
    }
    if (dom_parse_mode(mode, out->mode) != 0) {
        return -1;
    }
    strncpy(out->rid, rid, ROUTE_ID_MAX);
    out->rid[ROUTE_ID_MAX] = '\0';
    out->distance = distance;
    out->traffic = traffic;
    out->cost = cost;
    return 0;
}

int64_t dom_minutes(const Route *route) {
    int64_t speed = 80;
    if (strcmp(route->mode, "BUS") == 0) {
        speed = 500;
    } else if (strcmp(route->mode, "CAR") == 0) {
        speed = 750;
    }
    int64_t congestion = 10000 + route->traffic * 50;
    return (route->distance * congestion) / (speed * 10000);
}

int64_t dom_score(const Route *route) {
    return dom_minutes(route) * 1000 + route->cost / 50;
}

int dom_render(const Route *route, int64_t rank, char *out, size_t capacity) {
    int used;
    if (rank >= 0) {
        used = snprintf(out, capacity, "ROUTE rank=%" PRId64 " id=%s mode=%s",
                        rank, route->rid, route->mode);
    } else {
        used = snprintf(out, capacity, "ROUTE id=%s mode=%s", route->rid, route->mode);
    }
    if (used < 0 || (size_t)used >= capacity) {
        return cli_fail("INTERNAL");
    }
    size_t offset = (size_t)used;
    used = snprintf(out + offset, capacity - offset,
                    " distance=%" PRId64 " traffic=%" PRId64 " cost=%" PRId64
                    " minutes=%" PRId64 " score=%" PRId64,
                    route->distance, route->traffic, route->cost,
                    dom_minutes(route), dom_score(route));
    if (used < 0 || (size_t)used >= capacity - offset) {
        return cli_fail("INTERNAL");
    }
    return 0;
}
