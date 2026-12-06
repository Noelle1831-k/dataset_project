#include "app.hpp"

Summary summarize(const GameState &state) {
    std::vector<Enemy> living = alive_enemies(state);
    Summary summary;
    summary.alive = static_cast<int>(living.size());
    summary.threat_total = 0;
    summary.avg_hp = 0;
    summary.max_threat = 0;
    int hp_total = 0;
    for (size_t index = 0; index < living.size(); index += 1) {
        summary.threat_total += living[index].threat;
        hp_total += living[index].hp;
        if (living[index].threat > summary.max_threat) {
            summary.max_threat = living[index].threat;
        }
    }
    if (summary.alive > 0) {
        summary.avg_hp = hp_total / summary.alive;
    }
    return summary;
}

std::string stats_line(const GameState &state) {
    Summary summary = summarize(state);
    return "STATS level=" + std::to_string(state.level) +
           " alive=" + std::to_string(summary.alive) +
           " defeated=" + std::to_string(state.defeated) +
           " threat_total=" + std::to_string(summary.threat_total) +
           " avg_hp=" + std::to_string(summary.avg_hp) +
           " max_threat=" + std::to_string(summary.max_threat) +
           " score=" + std::to_string(state.score) +
           " energy=" + std::to_string(state.energy) +
           " stealth=" + std::to_string(state.stealth) +
           " pos=" + std::to_string(state.position);
}

std::string state_line(const GameState &state) {
    Summary summary = summarize(state);
    return "STATE level=" + std::to_string(state.level) +
           " tick=" + std::to_string(state.tick) +
           " pos=" + std::to_string(state.position) + "/" + std::to_string(rooms_for(state.level)) +
           " energy=" + std::to_string(state.energy) + "/" + std::to_string(state.max_energy) +
           " stealth=" + std::to_string(state.stealth) +
           " score=" + std::to_string(state.score) +
           " alive=" + std::to_string(summary.alive) +
           " defeated=" + std::to_string(state.defeated) +
           " down=" + std::to_string(state.down) +
           " history=" + std::to_string(history_depth(state));
}
