#include "app.hpp"

using namespace std;

int fold_code(const string &text) {
    int acc = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        acc = (acc * 31 + static_cast<int>(text[i])) % kHashMod;
    }
    return acc;
}

State new_state() {
    State state;
    state.seq = 0;
    return state;
}

Car *find_car(State &state, const string &cid) {
    for (size_t i = 0; i < state.cars.size(); i += 1) {
        if (state.cars[i].id == cid) {
            return &state.cars[i];
        }
    }
    return NULL;
}

int car_index(State &state, const string &cid) {
    int idx = 0;
    while (idx < static_cast<int>(state.cars.size())) {
        if (state.cars[idx].id == cid) {
            return idx;
        }
        idx += 1;
    }
    return -1;
}

State clone_state(const State &state) {
    State copy;
    for (size_t i = 0; i < state.cars.size(); i += 1) {
        copy.cars.push_back(state.cars[i]);
    }
    for (size_t i = 0; i < state.results.size(); i += 1) {
        copy.results.push_back(state.results[i]);
    }
    copy.seq = state.seq;
    return copy;
}

TrackProfile track_profile(const string &code) {
    int h = fold_code(code);
    TrackProfile prof;
    prof.laps = 2 + h % 3;
    prof.length_m = 2000 + ((h / 3) % 6) * 500;
    prof.turns = 4 + ((h / 7) % 5);
    prof.surface_bp = 900 + ((h / 11) % 101);
    return prof;
}
