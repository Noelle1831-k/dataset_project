#include "app.hpp"

namespace query {

std::vector<Player> allRanked(const GameState &state) {
    return ranking::sortPlayers(state.playerList());
}

std::vector<Player> scoreAtLeast(const GameState &state, int minimum) {
    std::vector<Player> selected;
    for (const Player &player : state.players) {
        if (player.score >= minimum) {
            selected.push_back(player);
        }
    }
    return ranking::sortPlayers(selected);
}

std::vector<Player> topRanked(const GameState &state, int amount) {
    std::vector<Player> ordered = ranking::sortPlayers(state.playerList());
    int limit = amount;
    if (limit > static_cast<int>(ordered.size())) {
        limit = static_cast<int>(ordered.size());
    }
    ordered.resize(limit);
    return ordered;
}

std::string formatRow(const Player &player) {
    return "P " + std::to_string(player.pid) + " " + std::to_string(player.pos) +
           " " + std::to_string(player.energy) + " " +
           std::to_string(player.score) + " " + std::to_string(player.laps) +
           " " + std::to_string(player.moves);
}

}  // namespace query
