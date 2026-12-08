#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> &modes() {
    static const vector<string> values{"bus", "train", "taxi"};
    return values;
}

const vector<string> &statuses() {
    static const vector<string> values{"ACTIVE", "DELAYED", "FULL", "IDLE"};
    return values;
}

bool valid_mode(const string &mode) {
    for (const string &candidate : modes()) {
        if (candidate == mode) {
            return true;
        }
    }
    return false;
}

bool valid_status(const string &status) {
    for (const string &candidate : statuses()) {
        if (candidate == status) {
            return true;
        }
    }
    return false;
}

Vehicle make_vehicle(const string &vid, const string &mode,
                     const string &route, i64 capacity) {
    Vehicle vehicle;
    vehicle.vid = vid;
    vehicle.mode = mode;
    vehicle.route = route;
    vehicle.capacity = capacity;
    return vehicle;
}

string status_of(const Vehicle &vehicle) {
    if (vehicle.passengers >= vehicle.capacity) {
        return "FULL";
    }
    if (vehicle.delay_sec > kDelayAlertSec) {
        return "DELAYED";
    }
    if (vehicle.passengers == 0) {
        return "IDLE";
    }
    return "ACTIVE";
}

i64 load_penalty(const Vehicle &vehicle) {
    if (vehicle.capacity <= 0) {
        return kDelayPenaltyCap;
    }
    const i64 scaled = (vehicle.passengers * kScoreBase) / vehicle.capacity;
    return scaled / kLoadDivisor;
}

i64 delay_penalty(const Vehicle &vehicle) {
    if (vehicle.delay_sec <= 0) {
        return 0;
    }
    const i64 raw = vehicle.delay_sec * kDelayFactor;
    return raw < kDelayPenaltyCap ? raw : kDelayPenaltyCap;
}

i64 score_of(const Vehicle &vehicle) {
    const i64 total = kScoreBase - load_penalty(vehicle) - delay_penalty(vehicle);
    return total < 0 ? 0 : total;
}

bool passengers_fit(const Vehicle &vehicle, i64 passengers) {
    return passengers >= 0 && passengers <= vehicle.capacity;
}

}  // namespace engine
