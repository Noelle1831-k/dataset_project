#include "app.h"

static const int COSTS[5][4] = {
    {20, 10, 5, 0},
    {10, 15, 0, 0},
    {15, 5, 0, 0},
    {5, 10, 0, 0},
    {25, 20, 5, 0}
};

PlanetConfig planet_config(const char *planet) {
    PlanetConfig config = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (strcmp(planet, "MARS") == 0) {
        config.capacity_bonus = 1;
        config.mine_bonus = 1;
        config.metal = 100;
        config.energy = 70;
        config.food = 40;
        config.pop = 3;
    } else if (strcmp(planet, "EUROPA") == 0) {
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

void create_state(State *state, const char *planet) {
    PlanetConfig config = planet_config(planet);
    memset(state, 0, sizeof(State));
    state->initialized = 1;
    snprintf(state->planet, sizeof(state->planet), "%s", planet);
    state->pop = config.pop;
    state->metal = config.metal;
    state->energy = config.energy;
    state->food = config.food;
    state->science = config.science;
    state->next_id = 2;
    state->structures[0].id = 1;
    state->structures[0].type = 0;
    state->structures[0].level = 2;
    state->structure_count = 1;
}

int base_cost(int type_id, int resource) {
    if (type_id < 0 || type_id >= 5 || resource < 0 || resource >= 4) {
        return 0;
    }
    return COSTS[type_id][resource];
}

Structure *find_structure(State *state, int structure_id) {
    int index = 0;
    for (index = 0; index < state->structure_count; index += 1) {
        if (state->structures[index].id == structure_id) {
            return &state->structures[index];
        }
    }
    return NULL;
}

int total_capacity(const State *state) {
    int capacity = planet_config(state->planet).capacity_bonus;
    int index = 0;
    for (index = 0; index < state->structure_count; index += 1) {
        const Structure *item = &state->structures[index];
        if (item->type == 0) {
            capacity += 4 * item->level;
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
