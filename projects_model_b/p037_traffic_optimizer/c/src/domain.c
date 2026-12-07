#include "common.h"

StatusCode dom_build(Road *road, const char *id, const char *source, const char *target,
                     int64_t distance, int64_t base, int64_t lanes) {
    memset(road, 0, sizeof(*road));
    snprintf(road->id, sizeof(road->id), "%s", id);
    snprintf(road->source, sizeof(road->source), "%s", source);
    snprintf(road->target, sizeof(road->target), "%s", target);
    road->distance = distance;
    road->base = base;
    road->lanes = lanes;
    if (distance <= 0 || base <= 0 || lanes <= 0) return ST_BAD_ARG;
    return ST_OK;
}

int64_t dom_capacity(const Road *road) {
    return road->lanes * CAPACITY_PER_LANE;
}

int64_t dom_congestion(const Road *road) {
    int64_t raw = road->flow * 10000 / dom_capacity(road);
    return raw > MAX_CONGESTION_BPS ? MAX_CONGESTION_BPS : raw;
}

int64_t dom_minutes(const Road *road) {
    return road->base + road->base * dom_congestion(road) / 10000 + road->accidents * 8;
}

const char *dom_status(const Road *road) {
    return road->closed ? "closed" : "open";
}

const char *dom_alert(const Road *road) {
    return dom_congestion(road) >= ALERT_BPS ? "HIGH" : "LOW";
}
