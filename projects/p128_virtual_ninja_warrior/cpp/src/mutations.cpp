#include "app.hpp"

std::string engage(GameState &state, int enemy_id, const std::string &weapon) {
    if (state.down == 1) {
        return "ERR DOWN";
    }
    int base = weapon_damage(weapon);
    if (base < 0) {
        return "ERR WEAPON";
    }
    Enemy *enemy = find_enemy(state, enemy_id);
    if (enemy == nullptr || enemy->alive == 0) {
        return "ERR NO_TARGET";
    }
    int bonus = (state.stealth + state.level) / 8;
    int net = base + bonus - enemy->armor;
    if (net < 1) {
        net = 1;
    }
    if (net >= enemy->hp) {
        enemy->hp = 0;
        enemy->alive = 0;
        state.defeated += 1;
        state.score += enemy->threat + 5 * state.level;
        state.energy -= 2;
        if (state.energy < 0) {
            state.energy = 0;
        }
        state.stealth += 2;
        if (state.stealth > 100) {
            state.stealth = 100;
        }
        state.tick += 1;
        if (state.energy == 0) {
            state.down = 1;
        }
        return "OK ENGAGE KILL " + std::to_string(enemy->id) + " dmg=" +
               std::to_string(net) + " score=" + std::to_string(state.score);
    }
    enemy->hp -= net;
    state.energy -= (enemy->armor + 1) * 2;
    if (state.energy < 0) {
        state.energy = 0;
    }
    state.stealth -= 3;
    if (state.stealth < 0) {
        state.stealth = 0;
    }
    state.tick += 1;
    if (state.energy == 0) {
        state.down = 1;
    }
    return "OK ENGAGE HIT " + std::to_string(enemy->id) + " dmg=" +
           std::to_string(net) + " hp=" + std::to_string(enemy->hp);
}

std::string move_step(GameState &state, int steps) {
    if (state.down == 1) {
        return "ERR DOWN";
    }
    if (steps < 1 || steps > 99) {
        return "ERR RANGE";
    }
    int target = state.position + steps;
    if (target > rooms_for(state.level)) {
        return "ERR BOUNDS";
    }
    int cost = steps * 2 + (steps * state.level) / 5;
    if (state.energy < cost) {
        return "ERR ENERGY";
    }
    state.position = target;
    state.energy -= cost;
    state.stealth -= steps;
    if (state.stealth < 0) {
        state.stealth = 0;
    }
    state.score += steps * 2;
    int trap = 0;
    if (target % 7 == 0) {
        trap = state.level * 3;
        state.energy -= trap;
        if (state.energy < 0) {
            state.energy = 0;
        }
    }
    state.tick += 1;
    if (state.energy == 0) {
        state.down = 1;
    }
    return "OK MOVE pos=" + std::to_string(state.position) + " energy=" +
           std::to_string(state.energy) + " stealth=" + std::to_string(state.stealth) +
           " trap=" + std::to_string(trap);
}
