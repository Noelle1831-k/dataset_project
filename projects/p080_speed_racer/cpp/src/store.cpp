#include "app.hpp"

Car::Car() : cid(""), hp(0), mass(0), grip(0), mode(0), tuned(0) {}

Car::Car(const std::string &id, int power, int weight, int traction, int kind)
    : cid(id), hp(power), mass(weight), grip(traction), mode(kind), tuned(0) {}

Race::Race() : rid(0), cid(""), track(0), ticks(0), laps(0), total(0) {}

Race::Race(int id, const std::string &car, int venue, int steps, int rounds, long long score)
    : rid(id), cid(car), track(venue), ticks(steps), laps(rounds), total(score) {}

State::State() : name(""), initialized(false), weather(0) {
    for (int i = 0; i < 4; i += 1) {
        overrides[i] = -1;
    }
}

void State::reset(const std::string &new_name) {
    name = new_name;
    initialized = false;
    cars.clear();
    races.clear();
    weather = 0;
    for (int i = 0; i < 4; i += 1) {
        overrides[i] = -1;
    }
}

Car *State::find_car(const std::string &cid) {
    for (size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].cid == cid) {
            return &cars[i];
        }
    }
    return NULL;
}

const Car *State::find_car(const std::string &cid) const {
    for (size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].cid == cid) {
            return &cars[i];
        }
    }
    return NULL;
}

int max_rid(const State &state) {
    int best = 0;
    for (size_t i = 0; i < state.races.size(); i += 1) {
        if (state.races[i].rid > best) {
            best = state.races[i].rid;
        }
    }
    return best;
}

std::vector<Race> races_for(const State &state, const std::string &cid) {
    std::vector<Race> rows;
    for (size_t i = 0; i < state.races.size(); i += 1) {
        if (state.races[i].cid == cid) {
            rows.push_back(state.races[i]);
        }
    }
    return rows;
}
