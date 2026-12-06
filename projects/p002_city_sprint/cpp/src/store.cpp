#include "app.hpp"

namespace city {
namespace store {

RaceState newState() {
    RaceState state;
    state.capacity = 0;
    state.initialized = false;
    state.elapsed = 0;
    return state;
}

void resetState(RaceState &state, int capacity) {
    state.capacity = capacity;
    state.initialized = true;
    state.elapsed = 0;
    state.racers.clear();
}

Racer *findRacer(RaceState &state, int rid) {
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        if (state.racers[index].rid == rid) {
            return &state.racers[index];
        }
    }
    return nullptr;
}

const Racer *findRacer(const RaceState &state, int rid) {
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        if (state.racers[index].rid == rid) {
            return &state.racers[index];
        }
    }
    return nullptr;
}

std::string canAdd(RaceState &state, int rid) {
    if (!state.initialized) {
        return "STATE";
    }
    if (static_cast<int>(state.racers.size()) >= state.capacity) {
        return "FULL";
    }
    if (findRacer(state, rid) != nullptr) {
        return "DUP";
    }
    return "";
}

void addRacer(RaceState &state, const Racer &racer) {
    state.racers.push_back(racer);
}

bool removeRacer(RaceState &state, int rid) {
    for (std::size_t index = 0; index < state.racers.size(); index += 1) {
        if (state.racers[index].rid == rid) {
            state.racers.erase(state.racers.begin() + static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }
    return false;
}

RaceState copyState(const RaceState &state) {
    RaceState copy;
    copy.capacity = state.capacity;
    copy.initialized = state.initialized;
    copy.elapsed = state.elapsed;
    copy.racers = state.racers;
    return copy;
}

void restoreState(RaceState &state, const RaceState &snapshot) {
    state.capacity = snapshot.capacity;
    state.initialized = snapshot.initialized;
    state.elapsed = snapshot.elapsed;
    state.racers = snapshot.racers;
}

}
}
