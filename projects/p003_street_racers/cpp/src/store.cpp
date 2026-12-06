#include "../src/app.hpp"

Car::Car() {
    cid = 0;
    speed = 0;
    handling = 0;
    nitro = 0;
    fuel = 0;
    pos = 0;
    heat = 0;
    busted = false;
    finished = false;
    order = 0;
}

Car::Car(int id, const std::string &label, int spd, int hnd, int nos, int gas) {
    cid = id;
    name = label;
    speed = spd;
    handling = hnd;
    nitro = nos;
    fuel = gas;
    pos = 0;
    heat = 0;
    busted = false;
    finished = false;
    order = 0;
}

Car Car::clone() const {
    Car copy(cid, name, speed, handling, nitro, fuel);
    copy.pos = pos;
    copy.heat = heat;
    copy.busted = busted;
    copy.finished = finished;
    copy.order = order;
    return copy;
}

std::string Car::status() const {
    if (busted) {
        return "BUSTED";
    }
    if (finished) {
        return "FINISHED";
    }
    return "RACING";
}

Race::Race() {
    initialized = false;
    track_len = 0;
    start_fuel = 0;
    heat_limit = 0;
    tick = 0;
    actions = 0;
    nitro_used = 0;
    finish_counter = 0;
}

void Race::reset(int track, int fuel, int limit) {
    initialized = true;
    track_len = track;
    start_fuel = fuel;
    heat_limit = limit;
    tick = 0;
    actions = 0;
    nitro_used = 0;
    finish_counter = 0;
    cars.clear();
    index.clear();
}

Snapshot Race::snapshot() const {
    Snapshot state;
    state.initialized = initialized;
    state.track_len = track_len;
    state.start_fuel = start_fuel;
    state.heat_limit = heat_limit;
    state.tick = tick;
    state.actions = actions;
    state.nitro_used = nitro_used;
    state.finish_counter = finish_counter;
    state.cars = cars;
    return state;
}

void Race::restore(const Snapshot &state) {
    initialized = state.initialized;
    track_len = state.track_len;
    start_fuel = state.start_fuel;
    heat_limit = state.heat_limit;
    tick = state.tick;
    actions = state.actions;
    nitro_used = state.nitro_used;
    finish_counter = state.finish_counter;
    cars = state.cars;
    reindex();
}

void Race::reindex() {
    index.clear();
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        index[cars[i].cid] = i;
    }
}

Car *Race::find(int cid) {
    std::map<int, std::size_t>::iterator it = index.find(cid);
    if (it == index.end()) {
        return NULL;
    }
    return &cars[it->second];
}

const Car *Race::find(int cid) const {
    std::map<int, std::size_t>::const_iterator it = index.find(cid);
    if (it == index.end()) {
        return NULL;
    }
    return &cars[it->second];
}

void Race::add_car(const Car &car) {
    index[car.cid] = cars.size();
    cars.push_back(car);
}

bool Race::full() const {
    return cars.size() >= static_cast<std::size_t>(MAX_CARS);
}
