#include "app.hpp"

using namespace std;

bool field_bounds(const string &field, int &low, int &high) {
    if (field == "speed") {
        low = 50;
        high = 400;
        return true;
    }
    if (field == "grip") {
        low = 10;
        high = 100;
        return true;
    }
    if (field == "reliability") {
        low = 1;
        high = 100;
        return true;
    }
    return false;
}

const char *add_car(State &state, const string &cid, const string &name,
                    int speed, int grip, int rel) {
    if (static_cast<int>(state.cars.size()) >= kMaxCars) {
        return "FULL";
    }
    if (find_car(state, cid) != NULL) {
        return "DUP_ID";
    }
    Car car;
    car.id = cid;
    car.name = name;
    car.speed = speed;
    car.grip = grip;
    car.reliability = rel;
    state.cars.push_back(car);
    return NULL;
}

const char *update_car(State &state, const string &cid, const string &field, int value) {
    Car *car = find_car(state, cid);
    if (car == NULL) {
        return "NOT_FOUND";
    }
    int low = 0;
    int high = 0;
    if (!field_bounds(field, low, high)) {
        return "BAD_FIELD";
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    if (field == "speed") {
        car->speed = value;
    } else if (field == "grip") {
        car->grip = value;
    } else {
        car->reliability = value;
    }
    return NULL;
}

const char *delete_car(State &state, const string &cid) {
    int idx = car_index(state, cid);
    if (idx < 0) {
        return "NOT_FOUND";
    }
    state.cars.erase(state.cars.begin() + idx);
    return NULL;
}

int race_time(const string &track, const Car &car) {
    TrackProfile prof = track_profile(track);
    int straight = (prof.length_m * 3600) / car.speed;
    int turn = (prof.turns * 12000) / car.grip;
    int lap = ((straight + turn) * prof.surface_bp) / 1000;
    int risk = (fold_code(track) * 7 + fold_code(car.id)) % 100;
    int penalty = 0;
    if (risk >= car.reliability) {
        penalty = 1500 + (risk % 7) * 250;
    }
    return lap * prof.laps + penalty;
}

bool record_race(State &state, const string &track, const Car &car, int &total) {
    if (static_cast<int>(state.results.size()) >= kMaxResults) {
        return false;
    }
    total = race_time(track, car);
    state.seq += 1;
    RaceResult res;
    res.track = track;
    res.car = car.id;
    res.ms = total;
    res.seq = state.seq;
    state.results.push_back(res);
    return true;
}
