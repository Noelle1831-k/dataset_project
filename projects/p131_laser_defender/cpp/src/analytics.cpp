#include "app.hpp"

namespace analytics {

std::string state_line(const GameState &state) {
    const Ship &ship = state.ship;
    std::string status = store::ship_down(state) ? "DESTROYED" : "ACTIVE";
    return "STATE " + status +
           " hull=" + std::to_string(ship.hull) +
           " maxhull=" + std::to_string(ship.max_hull) +
           " energy=" + std::to_string(ship.energy) +
           " maxenergy=" + std::to_string(ship.max_energy) +
           " shield=" + std::to_string(ship.shield) +
           " laser=" + std::to_string(ship.laser) +
           " x=" + std::to_string(ship.x) +
           " y=" + std::to_string(ship.y) +
           " tick=" + std::to_string(state.tick) +
           " score=" + std::to_string(state.score) +
           " kills=" + std::to_string(state.kills) +
           " damage=" + std::to_string(state.damage);
}

std::string stats_line(const GameState &state) {
    int enemies = store::count_kind(state, 'E');
    int obstacles = store::count_kind(state, 'O');
    int powerups = store::count_kind(state, 'P');
    int total_hp = 0;
    for (std::size_t index = 0; index < state.entities.size(); index += 1) {
        if (state.entities[index].kind == 'E') {
            total_hp += state.entities[index].hp;
        }
    }
    ThreatSummary summary = ranking::threat_summary(state);
    int nearest = ranking::nearest_enemy(state);
    return "STATS enemies=" + std::to_string(enemies) +
           " obstacles=" + std::to_string(obstacles) +
           " powerups=" + std::to_string(powerups) +
           " total_hp=" + std::to_string(total_hp) +
           " total_threat=" + std::to_string(summary.total) +
           " avg_threat=" + std::to_string(summary.average) +
           " median_threat=" + std::to_string(summary.median) +
           " max_threat=" + std::to_string(summary.maximum) +
           " high_threat=" + std::to_string(summary.high) +
           " nearest=" + std::to_string(nearest) +
           " score=" + std::to_string(state.score) +
           " kills=" + std::to_string(state.kills) +
           " damage=" + std::to_string(state.damage) +
           " tick=" + std::to_string(state.tick);
}

}
