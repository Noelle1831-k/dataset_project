#include "app.hpp"

#include <algorithm>

using namespace std;

int median_attack(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> data = values;
    sort(data.begin(), data.end());
    int middle = (int)data.size() / 2;
    if ((int)data.size() % 2 == 1) {
        return data[middle];
    }
    return (data[middle - 1] + data[middle]) / 2;
}

Analytics compute_stats(const GameState &state) {
    Analytics stats;
    stats.ships = (int)state.ships.size();
    stats.alive = 0;
    stats.total_attack = 0;
    stats.total_hull = 0;
    stats.total_fuel = 0;
    stats.kills = 0;
    vector<int> attacks;
    vector<int> planet_scores(state.planet_count + 1, 0);
    for (const Ship &ship : state.ships) {
        if (ship.alive != 1) {
            continue;
        }
        stats.alive += 1;
        stats.total_attack += ship.attack;
        stats.total_hull += ship.hull;
        stats.total_fuel += ship.fuel;
        stats.kills += ship.kills;
        attacks.push_back(ship.attack);
        planet_scores[ship.planet] += ship.attack;
    }
    stats.mean_attack = 0;
    if (stats.alive > 0) {
        stats.mean_attack = stats.total_attack / stats.alive;
    }
    stats.best_planet = 0;
    stats.best_score = 0;
    int planet = 1;
    while (planet <= state.planet_count) {
        if (planet_scores[planet] > stats.best_score) {
            stats.best_score = planet_scores[planet];
            stats.best_planet = planet;
        }
        planet += 1;
    }
    stats.median_attack = median_attack(attacks);
    return stats;
}
