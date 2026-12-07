#include "app.h"

static int compare_attacks(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int median_attack(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int data[MAX_SHIPS];
    int index = 0;
    while (index < count) {
        data[index] = values[index];
        index += 1;
    }
    qsort(data, (size_t)count, sizeof(int), compare_attacks);
    int middle = count / 2;
    if (count % 2 == 1) {
        return data[middle];
    }
    return (data[middle - 1] + data[middle]) / 2;
}

Analytics compute_stats(const GameState *state) {
    Analytics stats;
    memset(&stats, 0, sizeof(Analytics));
    stats.ships = state->ship_count;
    stats.alive = store_alive_count(state);
    int attacks[MAX_SHIPS];
    int attack_count = 0;
    int planet_scores[MAX_PLANETS + 1];
    memset(planet_scores, 0, sizeof(planet_scores));
    int index = 0;
    while (index < state->ship_count) {
        const Ship *ship = &state->ships[index];
        if (ship->alive == 1) {
            stats.total_attack += ship->attack;
            stats.total_hull += ship->hull;
            stats.total_fuel += ship->fuel;
            stats.kills += ship->kills;
            attacks[attack_count] = ship->attack;
            attack_count += 1;
            planet_scores[ship->planet] += ship->attack;
        }
        index += 1;
    }
    if (stats.alive > 0) {
        stats.mean_attack = stats.total_attack / stats.alive;
    }
    int planet = 1;
    while (planet <= state->planet_count) {
        if (planet_scores[planet] > stats.best_score) {
            stats.best_score = planet_scores[planet];
            stats.best_planet = planet;
        }
        planet += 1;
    }
    stats.median_attack = median_attack(attacks, attack_count);
    return stats;
}
