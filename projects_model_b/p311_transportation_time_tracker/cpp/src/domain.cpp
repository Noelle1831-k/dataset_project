#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> MODE_NAMES = {"walk", "bike", "car", "bus", "train"};
const vector<string> STATUS_NAMES = {"planned", "active", "done"};
const int STATUS_PLANNED = 0;
const int STATUS_ACTIVE = 1;
const int STATUS_DONE = 2;

i64 modeSpeed(const string &mode) {
    if (mode == "walk") {
        return 5000;
    }
    if (mode == "bike") {
        return 15000;
    }
    if (mode == "car") {
        return 30000;
    }
    if (mode == "bus") {
        return 20000;
    }
    return 60000;
}

bool usesTraffic(const string &mode) {
    return mode == "car" || mode == "bus";
}

} // namespace

const vector<string> &dom::modeNames() {
    return MODE_NAMES;
}

const vector<string> &dom::statusNames() {
    return STATUS_NAMES;
}

i64 dom::computeEstimate(const string &mode, i64 distance_m, i64 base_min,
                         i64 traffic_bps, i64 wait_min) {
    const i64 speed = modeSpeed(mode);
    const i64 travel = (distance_m * 60 + speed - 1) / speed;
    const i64 factor = usesTraffic(mode) ? traffic_bps : 0;
    const i64 adjusted = (travel * (10000 + factor) + 9999) / 10000;
    return base_min + wait_min + adjusted;
}

Trip dom::createTrip(const string &tid, const string &mode, i64 distance_m,
                     i64 base_min, i64 traffic_bps, i64 wait_min) {
    Trip trip;
    trip.tid = tid;
    trip.mode = mode;
    trip.distance_m = distance_m;
    trip.base_min = base_min;
    trip.traffic_bps = traffic_bps;
    trip.wait_min = wait_min;
    trip.status = STATUS_PLANNED;
    trip.actual_min = -1;
    trip.estimate_min = computeEstimate(mode, distance_m, base_min, traffic_bps, wait_min);
    return trip;
}

void dom::refreshEstimate(Trip &trip) {
    trip.estimate_min = computeEstimate(trip.mode, trip.distance_m, trip.base_min,
                                        trip.traffic_bps, trip.wait_min);
}

string dom::statusName(int status) {
    if (status == STATUS_ACTIVE) {
        return "active";
    }
    if (status == STATUS_DONE) {
        return "done";
    }
    return "planned";
}

bool dom::isLate(const Trip &trip) {
    return trip.status == STATUS_DONE && trip.actual_min > trip.estimate_min;
}

i64 dom::lateMinutes(const Trip &trip) {
    return isLate(trip) ? trip.actual_min - trip.estimate_min : 0;
}
