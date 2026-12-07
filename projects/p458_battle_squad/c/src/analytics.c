#include "app.h"

static int analytics_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return a - b;
}

void analytics_stats(State *state, char *out, int capacity) {
    int power_sum = 0;
    int armor_sum = 0;
    int hp_sum = 0;
    int total_score = 0;
    int scores[ROSTER_CAP];
    for (int index = 0; index < state->count; index += 1) {
        const Unit *unit = &state->units[index];
        power_sum += unit->power;
        armor_sum += unit->armor;
        hp_sum += unit->hp;
        int score = ranking_score(unit);
        scores[index] = score;
        total_score += score;
    }
    int count = state->count;
    int active = store_deployed_count(state);
    int average = 0;
    int median = 0;
    if (count > 0) {
        average = total_score / count;
        qsort(scores, (size_t)count, sizeof(int), analytics_compare);
        int middle = count / 2;
        if (count % 2 == 1) {
            median = scores[middle];
        } else {
            median = (scores[middle - 1] + scores[middle]) / 2;
        }
    }
    snprintf(out, (size_t)capacity, "STATS %d %d %d %d %d %d %d",
             count, active, power_sum, armor_sum, hp_sum, average, median);
}

BattleResult analytics_battle(State *state, int enemy_power, int enemy_armor, int enemy_hp) {
    BattleResult result;
    result.valid = 0;
    result.win = 0;
    result.rounds = 0;
    result.remaining = 0;
    Unit *units[ROSTER_CAP];
    int count = query_deployed(state, units, ROSTER_CAP);
    if (count == 0) {
        return result;
    }
    int attack = 0;
    int defense = 5 * count;
    int health = 0;
    int support = 0;
    for (int index = 0; index < count; index += 1) {
        Unit *unit = units[index];
        attack += unit->power;
        defense += unit->armor;
        health += unit->hp;
        if (unit->role == ROLE_DPS) {
            attack += unit->power / 2;
        } else if (unit->role == ROLE_TANK) {
            defense += unit->armor / 2;
            health += unit->hp / 4;
        } else if (unit->role == ROLE_SUPPORT) {
            attack += 10;
            support += 1;
        }
    }
    int max_health = health;
    int rounds = 1;
    result.valid = 1;
    while (enemy_hp > 0 && health > 0) {
        int damage = attack - enemy_armor;
        if (damage < 1) {
            damage = 1;
        }
        enemy_hp -= damage;
        if (enemy_hp <= 0) {
            result.win = 1;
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
            result.win = 0;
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
    result.win = 0;
    result.rounds = rounds;
    result.remaining = enemy_hp;
    return result;
}
