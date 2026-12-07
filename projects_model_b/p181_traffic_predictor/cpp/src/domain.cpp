#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const i64 HOUR_FACTORS[24] = {
    55, 45, 40, 40, 50, 70, 100, 150, 180, 145, 110, 105,
    110, 115, 120, 135, 165, 175, 155, 120, 95, 80, 70, 60
};

}  // namespace

Segment engine::make_segment(const string& sid, const string& corridor,
                             i64 length_m, i64 freeflow_kph,
                             i64 capacity_vph, i64 volume_vph) {
    Segment segment;
    segment.sid = sid;
    segment.corridor = corridor;
    segment.length_m = length_m;
    segment.freeflow_kph = freeflow_kph;
    segment.capacity_vph = capacity_vph;
    segment.volume_vph = volume_vph;
    segment.status = "OPEN";
    return segment;
}

string engine::classify(i64 ratio_bps) {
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

Forecast engine::predict(const Segment& segment, i64 hour) {
    Forecast result;
    result.demand = segment.volume_vph * HOUR_FACTORS[hour] / 100;
    i64 ratio = result.demand * 10000 / segment.capacity_vph;
    i64 speed = segment.freeflow_kph;
    if (result.demand > segment.capacity_vph) {
        i64 reduced = segment.freeflow_kph * segment.capacity_vph / result.demand;
        speed = std::max<i64>(5, reduced);
    }
    i64 free_sec = std::max<i64>(
        1, segment.length_m * 3600 / (segment.freeflow_kph * 1000));
    i64 travel_sec = std::max<i64>(
        1, segment.length_m * 3600 / (speed * 1000));
    result.speed = speed;
    result.travel = travel_sec;
    result.delay = std::max<i64>(0, travel_sec - free_sec);
    result.level = classify(ratio);
    result.alert = result.level == "SEVERE" ? 1 : 0;
    return result;
}
