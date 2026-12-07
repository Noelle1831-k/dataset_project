#include "common.hpp"
using namespace std;
using namespace engine;

Road engine::domBuild(const string &id, const string &from, const string &to,
                      i64 distance, i64 base, i64 lanes) {
    Road road;
    road.id = id;
    road.source = from;
    road.target = to;
    road.distance = distance;
    road.base = base;
    road.lanes = lanes;
    if (distance <= 0 || base <= 0 || lanes <= 0) throw runtime_error("ARG");
    return road;
}

i64 engine::domCapacity(const Road &road) { return road.lanes * CAPACITY_PER_LANE; }

i64 engine::domCongestion(const Road &road) {
    i64 raw = road.flow * 10000 / domCapacity(road);
    return min(raw, MAX_CONGESTION_BPS);
}

i64 engine::domMinutes(const Road &road) {
    return road.base + road.base * domCongestion(road) / 10000 + road.accidents * 8;
}

string engine::domStatus(const Road &road) { return road.closed ? "closed" : "open"; }

string engine::domAlert(const Road &road) {
    return domCongestion(road) >= ALERT_BPS ? "HIGH" : "LOW";
}
