#include "common.hpp"
using namespace std;
using namespace engine;

const unordered_map<string, array<int, 3>> engine::VEHICLES = {
    {"BOLT", {8, 1, -2}}, {"COMET", {2, 6, 1}}, {"TITAN", {-2, 1, 9}}};
const unordered_map<string, array<int, 3>> engine::SETUPS = {
    {"BALANCED", {0, 0, 0}}, {"SLICK", {4, 2, -2}}, {"GRIP", {-2, 0, 6}}};
const unordered_map<string, array<int, 4>> engine::TRACKS = {
    {"STREET", {2, 1, 1, 2400}},
    {"RING", {1, 1, 2, 3000}},
    {"ALPINE", {1, 2, 3, 3600}}};
const unordered_set<string> engine::WEATHERS = {"CLEAR", "RAIN", "FOG"};

array<int, 3> engine::dom_effective(const Racer &racer) {
    auto vehicle = VEHICLES.at(racer.vehicle);
    auto setup = SETUPS.at(racer.setup);
    int speed = racer.speed + vehicle[0] + setup[0];
    int accel = racer.accel + vehicle[1] + setup[1];
    int handling = racer.handling + vehicle[2] + setup[2];
    speed = max(0, min(120, speed));
    accel = max(0, min(120, accel));
    handling = max(0, min(120, handling));
    return {speed, accel, handling};
}

bool engine::dom_build_racer(const string &id, const string &vehicle, int speed,
                             int accel, int handling, Racer &racer,
                             const string &setup) {
    if (id.empty() || VEHICLES.count(vehicle) == 0 || SETUPS.count(setup) == 0) {
        return false;
    }
    if (speed < 1 || speed > 100 || accel < 1 || accel > 100 ||
        handling < 1 || handling > 100) {
        return false;
    }
    racer = Racer{id, vehicle, setup, speed, accel, handling, 0, 0, 0};
    return true;
}
