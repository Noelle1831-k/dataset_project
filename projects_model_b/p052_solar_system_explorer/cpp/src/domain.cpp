#include "common.hpp"

using namespace std;
using namespace engine;

const map<string, Body> engine::BODIES = {
    {"MERCURY", {10, 12}}, {"VENUS", {20, 18}}, {"EARTH", {30, 20}},
    {"MOON", {35, 15}}, {"MARS", {45, 25}}, {"JUPITER", {70, 40}},
    {"IO", {75, 30}}, {"EUROPA", {78, 35}}, {"SATURN", {95, 45}},
    {"TITAN", {100, 38}}, {"URANUS", {120, 50}}, {"NEPTUNE", {145, 55}},
};
const map<string, i64> engine::MODES = {{"ORBIT", 5000}, {"LAND", 10000}, {"DEEP", 15000}};
const map<string, i64> engine::UPGRADE_COSTS = {{"FUEL", 100}, {"HULL", 80}, {"LAB", 150}};

Mission Mission::clone() const {
    return *this;
}

i64 engine::route_cost(const string &origin, const string &target) {
    const i64 delta = BODIES.at(origin).dist > BODIES.at(target).dist
        ? BODIES.at(origin).dist - BODIES.at(target).dist
        : BODIES.at(target).dist - BODIES.at(origin).dist;
    return max<i64>(2, delta / 3);
}

i64 engine::scan_gain(const string &body, const string &mode, i64 lab) {
    const i64 base_gain = BODIES.at(body).base * MODES.at(mode) / 10000;
    return base_gain + base_gain * lab * 10 / 100;
}

i64 engine::deep_damage(const string &body) {
    return BODIES.at(body).base / 20;
}
