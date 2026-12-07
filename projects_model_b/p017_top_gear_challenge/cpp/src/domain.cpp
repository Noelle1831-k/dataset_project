#include "common.hpp"

using namespace std;

namespace engine {

const char *const kStatusRunning = "RUNNING";
const char *const kStatusFinished = "FINISHED";
const char *const kStatusTimeout = "TIMEOUT";
const char *const kStatusOutOfFuel = "OUT_OF_FUEL";
const char *const kStatusWorn = "WORN";

const vector<string> kModeNames = {"eco", "normal", "push"};

Car::Car(string id, string label, i64 speed_in, i64 grip_in, i64 fuel_in)
    : cid(std::move(id)),
      name(std::move(label)),
      speed(speed_in),
      grip(grip_in),
      cap(fuel_in),
      dist(0),
      ticks(0),
      fuel(fuel_in),
      wear(0),
      bonus(0),
      moves(0),
      status(kStatusRunning) {}

bool Car::active() const {
    return status == kStatusRunning;
}

Session::Session(string name, i64 laps_in, i64 limit_in)
    : track(std::move(name)), laps(laps_in), limit(limit_in), moves(0), undos(0) {}

i64 Session::targetDistance() const {
    return laps * kLapDistance;
}

Car buildCar(const string &cid, const string &name, i64 speed, i64 grip, i64 fuel) {
    return Car(cid, name, speed, grip, fuel);
}

Snapshot snapshotOf(const Car &car) {
    Snapshot snap;
    snap.cid = car.cid;
    snap.dist = car.dist;
    snap.ticks = car.ticks;
    snap.fuel = car.fuel;
    snap.wear = car.wear;
    snap.bonus = car.bonus;
    snap.moves = car.moves;
    snap.status = car.status;
    return snap;
}

void restoreCar(Car &car, const Snapshot &snap) {
    car.dist = snap.dist;
    car.ticks = snap.ticks;
    car.fuel = snap.fuel;
    car.wear = snap.wear;
    car.bonus = snap.bonus;
    car.moves = snap.moves;
    car.status = snap.status;
}

ModeRule modeOf(const string &mode) {
    if (mode == "eco") {
        return ModeRule{60, 2, 50, 4, 0};
    }
    if (mode == "push") {
        return ModeRule{130, 5, 10, 15, 5};
    }
    return ModeRule{100, 3, 25, 8, 2};
}

bool validCar(const Car &car) {
    if (car.speed < 10 || car.speed > 400) {
        return false;
    }
    if (car.grip < 0 || car.grip > 100) {
        return false;
    }
    if (car.fuel < 0 || car.fuel > car.cap) {
        return false;
    }
    if (car.wear < 0 || car.wear > 100) {
        return false;
    }
    return car.dist >= 0 && car.ticks >= 0 && car.bonus >= 0;
}

}  // namespace engine
