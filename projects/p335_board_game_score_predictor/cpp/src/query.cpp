#include "app.hpp"

#include <algorithm>

bool matches_skill(const Player &player, int low, int high) {
    return player.skill >= low && player.skill <= high;
}

void sort_by_pid(std::vector<Player> &players) {
    std::sort(players.begin(), players.end(), [](const Player &left, const Player &right) {
        if (left.pid < right.pid) {
            return true;
        }
        return false;
    });
}

std::vector<Player> filter_by_skill(const Store &store, int low, int high) {
    std::vector<Player> hits;
    for (size_t index = 0; index < store.players.size(); ++index) {
        const Player &player = store.players[index];
        if (matches_skill(player, low, high)) {
            hits.push_back(player);
        }
    }
    sort_by_pid(hits);
    return hits;
}

std::vector<Player> find_players(const Store &store, int low, int high) {
    return filter_by_skill(store, low, high);
}

std::string format_player_line(const Player &player) {
    std::string line = "PLAYER ";
    line += std::to_string(player.pid);
    line += " " + player.name;
    line += " " + std::to_string(player.skill);
    line += " " + std::to_string(player.form);
    line += " " + std::to_string(player.exp);
    line += " " + player.strategy;
    line += " " + std::to_string(player.games);
    return line;
}

std::vector<std::string> render_matches(const std::vector<Player> &players) {
    std::vector<std::string> lines;
    for (size_t index = 0; index < players.size(); ++index) {
        lines.push_back(format_player_line(players[index]));
    }
    lines.push_back("FIND count=" + std::to_string(players.size()));
    return lines;
}
