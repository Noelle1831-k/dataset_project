#include "common.h"

static const int64_t DEMAND_FACTORS[24] = {
    6200, 5600, 5200, 5400, 6100, 7200, 8500, 9600,
    10400, 10100, 9300, 9000, 9200, 9500, 9800, 10300,
    11000, 11800, 12200, 11400, 9800, 8500, 7600, 6900
};

const char *dom_status_name(int64_t status)
{
    return status == 1 ? "closed" : "open";
}

int64_t dom_base_time_sec(const Segment *segment)
{
    return (segment->length_m * 3600) / (segment->speed_kph * 1000);
}

int64_t dom_demand_volume(const Segment *segment, int64_t horizon)
{
    return (segment->volume_vph * DEMAND_FACTORS[horizon - 1]) / 10000;
}

int64_t dom_congestion_bps(const Segment *segment, int64_t horizon)
{
    int64_t pressure;
    if (segment->status == 1) {
        return 10000;
    }
    pressure = (dom_demand_volume(segment, horizon) * 10000) / segment->capacity_vph;
    pressure += segment->incidents * 900;
    return pressure > 10000 ? 10000 : pressure;
}

int64_t dom_delay_sec(const Segment *segment, int64_t horizon)
{
    const int64_t base = dom_base_time_sec(segment);
    return base + (base * dom_congestion_bps(segment, horizon)) / 10000;
}

const char *dom_level_name(int64_t value)
{
    if (value >= 8500) {
        return "severe";
    }
    if (value >= 6500) {
        return "heavy";
    }
    if (value >= 4000) {
        return "moderate";
    }
    return "free";
}

bool dom_invariant(const Segment *segment)
{
    return segment->length_m >= 1 && segment->length_m <= 200000 &&
        segment->speed_kph >= 1 && segment->speed_kph <= 200 &&
        segment->capacity_vph >= 1 && segment->capacity_vph <= 100000 &&
        segment->volume_vph >= 0 && segment->volume_vph <= 100000 &&
        segment->incidents >= 0 && segment->incidents <= 10 &&
        (segment->status == 0 || segment->status == 1);
}

void dom_build_segment(Segment *segment, const char *sid, const char *origin,
                       const char *dest, int64_t length_m, int64_t speed_kph,
                       int64_t capacity_vph, int64_t volume_vph,
                       int64_t incidents, int64_t status, int64_t seq)
{
    snprintf(segment->sid, MAX_ID_LEN + 1, "%s", sid);
    snprintf(segment->origin, MAX_ID_LEN + 1, "%s", origin);
    snprintf(segment->dest, MAX_ID_LEN + 1, "%s", dest);
    segment->length_m = length_m;
    segment->speed_kph = speed_kph;
    segment->capacity_vph = capacity_vph;
    segment->volume_vph = volume_vph;
    segment->incidents = incidents;
    segment->status = status;
    segment->seq = seq;
}
