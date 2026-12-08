#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::domModeName(DriveMode mode) {
    switch (mode) {
        case DriveMode::Attack: return "ATTACK";
        case DriveMode::Conserve: return "CONSERVE";
        default: return "PACE";
    }
}

i64 engine::domModeCost(DriveMode mode) {
    switch (mode) {
        case DriveMode::Attack: return 9;
        case DriveMode::Conserve: return 3;
        default: return 6;
    }
}

i64 engine::domModeMultiplier(DriveMode mode) {
    switch (mode) {
        case DriveMode::Attack: return 112;
        case DriveMode::Conserve: return 86;
        default: return 100;
    }
}

bool engine::domValid(const Car &car) {
    return car.speed >= 1 && car.speed <= 100 && car.grip >= 1 && car.grip <= 100 &&
           car.boost >= 1 && car.boost <= 100 && car.aggression >= 0 && car.aggression <= 100;
}

Car engine::domMakeCar(const string &cid, const string &team, i64 speed, i64 grip,
                       i64 boost, DriveMode mode, i64 aggression) {
    Car car;
    car.cid = cid;
    car.team = team;
    car.speed = speed;
    car.grip = grip;
    car.boost = boost;
    car.mode = mode;
    car.aggression = aggression;
    return car;
}

i64 engine::domTickDelta(const Car &car, const RaceConfig &config) {
    i64 base = car.speed + (car.grip * 2) / 5 + car.boost / 5;
    i64 surfaceMod = 100 + config.surface / 4;
    i64 aggressionMod = 100 + car.aggression / 20;
    return base * surfaceMod * aggressionMod * domModeMultiplier(car.mode) / 1000000;
}

i64 engine::domObstacleLoss(const Car &car) {
    return 8 + (100 - car.grip) / 10;
}

i64 engine::domFinishBonus(i64 position) {
    i64 bonus = 400 - (position - 1) * 60;
    return bonus > 0 ? bonus : 0;
}
