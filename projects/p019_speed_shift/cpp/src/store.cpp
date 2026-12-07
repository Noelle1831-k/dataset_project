#include "app.hpp"

namespace store {

const ll MAX_CARS = 64;
const ll MAX_TRACKS = 32;
const ll MAX_RACES = 512;

Engine newEngine() {
    Engine engine;
    engine.nextRace = 1;
    return engine;
}

int findCarIndex(const Engine &engine, const std::string &id) {
    for (size_t i = 0; i < engine.cars.size(); i += 1) {
        if (engine.cars[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int findTrackIndex(const Engine &engine, const std::string &id) {
    for (size_t i = 0; i < engine.tracks.size(); i += 1) {
        if (engine.tracks[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Snapshot snapshot(const Engine &engine) {
    Snapshot snap;
    snap.cars = engine.cars;
    snap.tracks = engine.tracks;
    snap.races = engine.races;
    snap.nextRace = engine.nextRace;
    return snap;
}

void restore(Engine &engine, const Snapshot &snap) {
    engine.cars = snap.cars;
    engine.tracks = snap.tracks;
    engine.races = snap.races;
    engine.nextRace = snap.nextRace;
}

Car &addCar(Engine &engine, const std::string &id, ll top, ll accel, ll handling) {
    if (static_cast<ll>(engine.cars.size()) >= MAX_CARS) {
        throw parser::CliError{"CAPACITY"};
    }
    Car car;
    car.id = id;
    car.top = top;
    car.accel = accel;
    car.handling = handling;
    car.races = 0;
    car.best = 0;
    car.wear = 0;
    car.time = 0;
    engine.cars.push_back(car);
    return engine.cars.back();
}

Track &addTrack(Engine &engine, const std::string &id, ll length, ll corners) {
    if (static_cast<ll>(engine.tracks.size()) >= MAX_TRACKS) {
        throw parser::CliError{"CAPACITY"};
    }
    Track track;
    track.id = id;
    track.length = length;
    track.corners = corners;
    track.runs = 0;
    engine.tracks.push_back(track);
    return engine.tracks.back();
}

Race &addRace(Engine &engine, const Race &record) {
    if (static_cast<ll>(engine.races.size()) >= MAX_RACES) {
        throw parser::CliError{"CAPACITY"};
    }
    Race race = record;
    race.seq = engine.nextRace;
    race.id = "R" + std::to_string(engine.nextRace);
    engine.nextRace += 1;
    engine.races.push_back(race);
    return engine.races.back();
}

}  // namespace store
