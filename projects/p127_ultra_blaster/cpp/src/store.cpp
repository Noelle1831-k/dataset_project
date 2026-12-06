#include "app.hpp"

State init_state(int width, int height, int fuel) {
    State state;
    state.tick = 0;
    state.width = width;
    state.height = height;
    state.px = 0;
    state.py = 0;
    state.hull = HULL_START;
    state.fuel = fuel;
    state.level = 1;
    state.score = 0;
    state.credits = 0;
    state.kills = 0;
    state.collisions = 0;
    state.over = false;
    state.enemies.clear();
    return state;
}

Enemy *find_enemy(State &state, const string &eid) {
    for (size_t i = 0; i < state.enemies.size(); i += 1) {
        if (state.enemies[i].id == eid) {
            return &state.enemies[i];
        }
    }
    return nullptr;
}

vector<Enemy *> alive_enemies(State &state) {
    vector<Enemy *> result;
    for (size_t i = 0; i < state.enemies.size(); i += 1) {
        if (state.enemies[i].alive) {
            result.push_back(&state.enemies[i]);
        }
    }
    return result;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int count_alive(const State &state) {
    int total = 0;
    for (size_t i = 0; i < state.enemies.size(); i += 1) {
        if (state.enemies[i].alive) {
            total += 1;
        }
    }
    return total;
}
