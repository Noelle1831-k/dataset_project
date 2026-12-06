#include "app.hpp"

using namespace std;

void reset_state(GameState &state, int radius, int interval, int amount, int player_hp) {
    state.initialized = true;
    state.tick = 0;
    state.arena = radius;
    state.init_radius = radius;
    state.shrink_interval = interval;
    state.shrink_amount = amount;
    state.max_hp = player_hp;
    state.hp = player_hp;
    state.ammo = 10;
    state.score = 0;
    state.kills = 0;
    state.combo = 0;
    state.best_combo = 0;
    state.shots = 0;
    state.hits = 0;
    state.alive = true;
    state.enemies.clear();
}

Enemy *find_enemy(GameState &state, const string &eid) {
    for (size_t index = 0; index < state.enemies.size(); index += 1) {
        if (state.enemies[index].eid == eid) {
            return &state.enemies[index];
        }
    }
    return nullptr;
}

bool add_enemy(GameState &state, const Enemy &enemy) {
    state.enemies.push_back(enemy);
    return true;
}

bool drop_enemy(GameState &state, const string &eid) {
    for (size_t index = 0; index < state.enemies.size(); index += 1) {
        if (state.enemies[index].eid == eid) {
            state.enemies.erase(state.enemies.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

int enemy_count(const GameState &state) {
    return static_cast<int>(state.enemies.size());
}

GameState clone_state(const GameState &state) {
    GameState copy = state;
    copy.enemies = state.enemies;
    return copy;
}
