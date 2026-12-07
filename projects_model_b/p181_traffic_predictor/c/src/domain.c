#include "common.h"

static const int64_t HOUR_FACTORS[24] = {
    55, 45, 40, 40, 50, 70, 100, 150, 180, 145, 110, 105,
    110, 115, 120, 135, 165, 175, 155, 120, 95, 80, 70, 60
};

Segment dom_make_segment(const char *id, const char *corridor,
                         int64_t length_m, int64_t freeflow_kph,
                         int64_t capacity_vph, int64_t volume_vph)
{
    Segment segment;
    memset(&segment, 0, sizeof(segment));
    snprintf(segment.id, sizeof(segment.id), "%s", id);
    snprintf(segment.corridor, sizeof(segment.corridor), "%s", corridor);
    segment.length_m = length_m;
    segment.freeflow_kph = freeflow_kph;
    segment.capacity_vph = capacity_vph;
    segment.volume_vph = volume_vph;
    segment.closed = false;
    return segment;
}

const char *dom_classify(int64_t ratio_bps)
{
    if (ratio_bps < 6000) {
        return "FREE";
    }
    if (ratio_bps < 9000) {
        return "LIGHT";
    }
    if (ratio_bps < 11000) {
        return "MODERATE";
    }
    if (ratio_bps < 14000) {
        return "HEAVY";
    }
    return "SEVERE";
}

Forecast dom_predict(const Segment *segment, int64_t hour)
{
    Forecast forecast;
    memset(&forecast, 0, sizeof(forecast));
    forecast.demand = segment->volume_vph * HOUR_FACTORS[hour] / 100;
    int64_t ratio = forecast.demand * 10000 / segment->capacity_vph;
    int64_t speed = segment->freeflow_kph;
    if (forecast.demand > segment->capacity_vph) {
        int64_t reduced = segment->freeflow_kph * segment->capacity_vph
                          / forecast.demand;
        speed = reduced < 5 ? 5 : reduced;
    }
    int64_t free_sec = segment->length_m * 3600
                       / (segment->freeflow_kph * 1000);
    if (free_sec < 1) {
        free_sec = 1;
    }
    int64_t travel_sec = segment->length_m * 3600 / (speed * 1000);
    if (travel_sec < 1) {
        travel_sec = 1;
    }
    forecast.speed = speed;
    forecast.travel = travel_sec;
    forecast.delay = travel_sec > free_sec ? travel_sec - free_sec : 0;
    forecast.level = dom_classify(ratio);
    forecast.alert = strcmp(forecast.level, "SEVERE") == 0 ? 1 : 0;
    return forecast;
}
