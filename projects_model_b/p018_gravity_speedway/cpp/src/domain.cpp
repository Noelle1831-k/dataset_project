#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::craft_names() {
    return {"VECTOR", "PHOTON", "NEBULA"};
}

vector<string> engine::status_names() {
    return {"READY", "ACTIVE", "LOW", "FINISHED"};
}

Racer engine::build_racer(const string &id, const string &craft, i64 accel,
                          i64 handling) {
    Racer racer;
    racer.id = id;
    racer.craft = craft;
    racer.accel = accel;
    racer.handling = handling;
    return racer;
}

i64 engine::capacity(const Racer &racer) {
    i64 accel_bonus = 45;
    i64 handling_bonus = 0;
    if (racer.craft == "VECTOR") {
        accel_bonus = 20;
        handling_bonus = 25;
    } else if (racer.craft == "PHOTON") {
        accel_bonus = 35;
        handling_bonus = 10;
    } else {
        accel_bonus = 25;
        handling_bonus = 20;
    }
    return racer.accel * 25 + accel_bonus + racer.handling * 10 + handling_bonus;
}

i64 engine::segment_gain(const Racer &racer, i64 throttle, i64 steer) {
    i64 absolute_steer = steer < 0 ? -steer : steer;
    i64 raw = capacity(racer) * throttle - absolute_steer * 12 * throttle;
    return raw < 25 ? 25 : raw;
}

i64 engine::energy_cost(const Racer &racer, i64 throttle, i64 steer) {
    i64 absolute_steer = steer < 0 ? -steer : steer;
    i64 raw = throttle * 30 + absolute_steer * 10 - racer.handling * 2;
    return raw < 5 ? 5 : raw;
}

string engine::status_for(i64 distance, i64 energy) {
    if (distance >= kFinishLine) {
        return "FINISHED";
    }
    if (energy <= kLowEnergy) {
        return "LOW";
    }
    return "ACTIVE";
}
