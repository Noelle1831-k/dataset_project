#include "app.hpp"

const int MAX_HISTORY = 64;

GameState new_state() {
    GameState state;
    state.level = 0;
    state.energy = 0;
    state.max_energy = 0;
    state.stealth = 0;
    state.position = 0;
    state.score = 0;
    state.tick = 0;
    state.defeated = 0;
    state.down = 0;
    return state;
}

int rooms_for(int level) {
    return 5 * level;
}

std::vector<Enemy> generate_enemies(int level) {
    std::vector<Enemy> enemies;
    int count = 4 + level;
    for (int index = 0; index < count; index += 1) {
        Enemy enemy;
        enemy.hp = 24 + ((index * 17 + level * 11) % 37);
        enemy.max_hp = enemy.hp;
        enemy.armor = (index * 5 + level * 3) % 7;
        enemy.threat = enemy.hp * 2 + enemy.armor * 3 + (index % 3) * level;
        enemy.id = index + 1;
        enemy.alive = 1;
        enemies.push_back(enemy);
    }
    return enemies;
}

Enemy *find_enemy(GameState &state, int enemy_id) {
    for (size_t index = 0; index < state.enemies.size(); index += 1) {
        if (state.enemies[index].id == enemy_id) {
            return &state.enemies[index];
        }
    }
    return nullptr;
}

std::vector<Enemy> alive_enemies(const GameState &state) {
    std::vector<Enemy> living;
    for (size_t index = 0; index < state.enemies.size(); index += 1) {
        if (state.enemies[index].alive == 1) {
            living.push_back(state.enemies[index]);
        }
    }
    return living;
}

Snapshot make_snapshot(const GameState &state) {
    Snapshot saved;
    saved.level = state.level;
    saved.energy = state.energy;
    saved.max_energy = state.max_energy;
    saved.stealth = state.stealth;
    saved.position = state.position;
    saved.score = state.score;
    saved.tick = state.tick;
    saved.defeated = state.defeated;
    saved.down = state.down;
    saved.enemies = state.enemies;
    return saved;
}

int weapon_damage(const std::string &name) {
    if (name == "KATANA") {
        return 14;
    } else if (name == "SHURIKEN") {
        return 8;
    } else if (name == "STAFF") {
        return 11;
    }
    return -1;
}
