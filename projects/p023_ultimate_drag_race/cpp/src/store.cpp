#include "app.hpp"

Car makeCar(const std::string &cid, int accel, int topSpeed, int nitro) {
    Car car;
    car.id = cid;
    car.accel = accel;
    car.topSpeed = topSpeed;
    car.nitro = nitro;
    car.best = 0;
    car.wins = 0;
    car.races = 0;
    return car;
}

Race makeRace(int ia, int ib, const std::string &cidA, const std::string &cidB) {
    Race race;
    race.ia = ia;
    race.ib = ib;
    race.a = cidA;
    race.b = cidB;
    race.posA = 0;
    race.posB = 0;
    race.spdA = 0;
    race.spdB = 0;
    race.boostA = 0;
    race.boostB = 0;
    race.ticks = 0;
    race.active = true;
    race.winner = "";
    race.time = 0;
    return race;
}

Engine newEngine() {
    Engine eng;
    eng.trackLen = 0;
    eng.hasRace = false;
    eng.race = Race();
    eng.racesDone = 0;
    return eng;
}

int findCar(const Engine &eng, const std::string &cid) {
    for (std::size_t i = 0; i < eng.cars.size(); i += 1) {
        if (eng.cars[i].id == cid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Car *getCar(Engine &eng, const std::string &cid) {
    int index = findCar(eng, cid);
    if (index < 0) {
        return nullptr;
    }
    return &eng.cars[static_cast<std::size_t>(index)];
}

Snapshot cloneState(const Engine &eng) {
    Snapshot snap;
    snap.trackLen = eng.trackLen;
    snap.cars = eng.cars;
    snap.hasRace = eng.hasRace;
    snap.race = eng.race;
    snap.racesDone = eng.racesDone;
    snap.label = "";
    return snap;
}

void restoreState(Engine &eng, const Snapshot &snap) {
    eng.trackLen = snap.trackLen;
    eng.cars = snap.cars;
    eng.hasRace = snap.hasRace;
    eng.race = snap.race;
    eng.racesDone = snap.racesDone;
}
