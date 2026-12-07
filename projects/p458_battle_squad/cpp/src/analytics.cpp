#include "app.hpp"

std::string stats_line(State &state) {
    int power_sum = 0;
    int armor_sum = 0;
    int hp_sum = 0;
    int total_score = 0;
    for (int i = 0; i < (int)state.units.size(); i += 1) {
        const Unit &unit = state.units[i];
        power_sum += unit.power;
        armor_sum += unit.armor;
        hp_sum += unit.hp;
        total_score += unit_score(unit);
    }
    int count = (int)state.units.size();
    int active = deployed_count(state);
    int average = 0;
    int median = 0;
    if (count > 0) {
        average = total_score / count;
        std::vector<int> scores;
        for (int i = 0; i < count; i += 1) {
            scores.push_back(unit_score(state.units[i]));
        }
        std::sort(scores.begin(), scores.end());
        int middle = count / 2;
        if (count % 2 == 1) {
            median = scores[middle];
        } else {
            median = (scores[middle - 1] + scores[middle]) / 2;
        }
    }
    char buffer[160];
    std::snprintf(buffer, sizeof(buffer), "STATS %d %d %d %d %d %d %d",
                  count, active, power_sum, armor_sum, hp_sum, average, median);
    return std::string(buffer);
}

BattleResult battle(State &state, int enemy_power, int enemy_armor, int enemy_hp) {
    BattleResult result;
    result.valid = false;
    result.win = false;
    result.rounds = 0;
    result.remaining = 0;
    std::vector<Unit *> units = deployed_units(state);
    if (units.empty()) {
        return result;
    }
    int attack = 0;
    int defense = 5 * (int)units.size();
    int health = 0;
    int support = 0;
    for (int i = 0; i < (int)units.size(); i += 1) {
        Unit *unit = units[i];
        attack += unit->power;
        defense += unit->armor;
        health += unit->hp;
        if (unit->role == "DPS") {
            attack += unit->power / 2;
        } else if (unit->role == "TANK") {
            defense += unit->armor / 2;
            health += unit->hp / 4;
        } else if (unit->role == "SUPPORT") {
            attack += 10;
            support += 1;
        }
    }
    int max_health = health;
    int rounds = 1;
    result.valid = true;
    while (enemy_hp > 0 && health > 0) {
        int damage = attack - enemy_armor;
        if (damage < 1) {
            damage = 1;
        }
        enemy_hp -= damage;
        if (enemy_hp <= 0) {
            result.win = true;
            result.rounds = rounds;
            result.remaining = health;
            return result;
        }
        int incoming = enemy_power - defense;
        if (incoming < 1) {
            incoming = 1;
        }
        health -= incoming;
        if (health <= 0) {
            result.win = false;
            result.rounds = rounds;
            result.remaining = enemy_hp;
            return result;
        }
        health += support * 8;
        if (health > max_health) {
            health = max_health;
        }
        rounds += 1;
    }
    result.win = false;
    result.rounds = rounds;
    result.remaining = enemy_hp;
    return result;
}
