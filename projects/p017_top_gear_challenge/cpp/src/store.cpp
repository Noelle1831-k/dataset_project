#include "app.hpp"

State fresh_state() {
    State state;
    state.initialized = false;
    state.track_len = 0;
    state.time_limit = 0;
    state.fuel_cap = 0;
    state.retired = 0;
    return state;
}

void reset_state(State &state, int track_len, int time_limit, int fuel_cap) {
    state.initialized = true;
    state.track_len = track_len;
    state.time_limit = time_limit;
    state.fuel_cap = fuel_cap;
    state.cars.clear();
    state.retired = 0;
    state.history.clear();
}

int find_index(const State &state, const std::string &cid) {
    for (std::size_t index = 0; index < state.cars.size(); index += 1) {
        if (state.cars[index].cid == cid) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

Car *find_car(State &state, const std::string &cid) {
    int index = find_index(state, cid);
    if (index < 0) {
        return nullptr;
    }
    return &state.cars[static_cast<std::size_t>(index)];
}

bool add_car(State &state, const std::string &cid, int speed, int eff) {
    if (state.cars.size() >= 64) {
        return false;
    }
    Car car;
    car.cid = cid;
    car.speed = speed;
    car.eff = eff;
    car.pos = 0;
    car.fuel = state.fuel_cap;
    car.elapsed = 0;
    car.points = 0;
    car.finished = 0;
    state.cars.push_back(car);
    return true;
}

void remove_car(State &state, int index) {
    state.cars.erase(state.cars.begin() + index);
}
