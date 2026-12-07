#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string dom_status_name(i64 status) {
    return status == CLOSED ? "closed" : "open";
}

i64 dom_base_time_sec(const Segment &segment) {
    return (segment.length_m * 3600) / (segment.speed_kph * 1000);
}

i64 dom_demand_volume(const Segment &segment, i64 horizon) {
    const i64 factor = DEMAND_FACTORS[horizon - 1];
    return (segment.volume_vph * factor) / 10000;
}

i64 dom_congestion_bps(const Segment &segment, i64 horizon) {
    if (segment.status == CLOSED) {
        return CONGESTION_CAP_BPS;
    }
    const i64 predicted = dom_demand_volume(segment, horizon);
    i64 pressure = (predicted * 10000) / segment.capacity_vph;
    pressure += segment.incidents * INCIDENT_PENALTY_BPS;
    return min(CONGESTION_CAP_BPS, pressure);
}

i64 dom_delay_sec(const Segment &segment, i64 horizon) {
    const i64 base = dom_base_time_sec(segment);
    return base + (base * dom_congestion_bps(segment, horizon)) / 10000;
}

string dom_level_name(i64 value) {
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

bool dom_invariant(const Segment &segment) {
    return segment.length_m >= 1 && segment.length_m <= 200000 &&
           segment.speed_kph >= 1 && segment.speed_kph <= 200 &&
           segment.capacity_vph >= 1 && segment.capacity_vph <= 100000 &&
           segment.volume_vph >= 0 && segment.volume_vph <= 100000 &&
           segment.incidents >= 0 && segment.incidents <= 10 &&
           (segment.status == OPEN || segment.status == CLOSED);
}

}  // namespace engine
