#include "app.hpp"

static const int COSTS[5][4] = {
    {20, 10, 5, 0},
    {10, 15, 0, 0},
    {15, 5, 0, 0},
    {5, 10, 0, 0},
    {25, 20, 5, 0}
};

PlanetConfig planet_config(const std::string &planet) {
    PlanetConfig config{};
    if (planet == "MARS") {
        config.capacity_bonus = 1;
        config.mine_bonus = 1;
        config.metal = 100;
        config.energy = 70;
        config.food = 40;
        config.pop = 3;
    } else if (planet == "EUROPA") {
        config.solar_bonus = 1;
        config.metal = 80;
        config.energy = 100;
        config.food = 45;
        config.pop = 3;
    } else {
        config.capacity_bonus = 2;
        config.farm_bonus = 1;
        config.metal = 90;
        config.energy = 80;
        config.food = 50;
        config.pop = 4;
    }
    return config;
}

State create_state(const std::string &planet) {
    PlanetConfig config = planet_config(planet);
    State state;
    state.initialized = true;
    state.planet = planet;
    state.pop = config.pop;
    state.metal = config.metal;
    state.energy = config.energy;
    state.food = config.food;
    state.science = config.science;
    state.next_id = 2;
    Structure starter{1, 0, 2};
    state.structures.push_back(starter);
    return state;
}

int base_cost(int type_id, int resource) {
    if (type_id < 0 || type_id >= 5 || resource < 0 || resource >= 4) {
        return 0;
    }
    return COSTS[type_id][resource];
}

Structure *find_structure(State &state, int structure_id) {
    for (std::size_t index = 0; index < state.structures.size(); index += 1) {
        if (state.structures[index].id == structure_id) {
            return &state.structures[index];
        }
    }
    return nullptr;
}

int total_capacity(const State &state) {
    int capacity = planet_config(state.planet).capacity_bonus;
    for (std::size_t index = 0; index < state.structures.size(); index += 1) {
        const Structure &item = state.structures[index];
        if (item.type == 0) {
            capacity += 4 * item.level;
        }
    }
    return capacity;
}

int clamp_resource(int value) {
    if (value > MAX_RESOURCE) {
        return MAX_RESOURCE;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}
