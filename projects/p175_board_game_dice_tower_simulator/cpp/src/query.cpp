#include "app.hpp"

namespace app {

std::string cmdQuery(const Game &game, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return ERR_ARGS;
    }
    long long pid = 0;
    if (!requireRange(args[0], 1, 100000, pid)) {
        return ERR_NUM;
    }
    std::map<int, int>::const_iterator it = game.index.find(static_cast<int>(pid));
    if (it == game.index.end()) {
        return ERR_NOT_FOUND;
    }
    const Player &player = game.players[static_cast<size_t>(it->second)];
    return "OK QUERY " + std::to_string(player.pid) + " " + player.name + " " +
           std::to_string(player.tokens) + " " + std::to_string(player.score) + " " +
           std::to_string(player.rolls);
}

std::vector<Player> filterByScore(const std::vector<Player> &players, long long minimum) {
    std::vector<Player> selected;
    for (size_t i = 0; i < players.size(); i += 1) {
        if (players[i].score < minimum) {
            continue;
        }
        selected.push_back(players[i]);
    }
    return selected;
}

std::string tierReport(const Game &game) {
    if (game.tiers.empty()) {
        return "";
    }
    std::string out = "TIERS";
    for (size_t i = 0; i < game.tiers.size(); i += 1) {
        out += " " + std::to_string(game.tiers[i]);
    }
    return out;
}

std::string reportState(const Game &game, const History &hist) {
    std::string head = "OK STATE " + std::to_string(game.seed) + " " +
                       std::to_string(game.tiers.size()) + " " +
                       std::to_string(game.players.size()) + " " +
                       std::to_string(game.rolls.size()) + " " +
                       std::to_string(depth(hist));
    std::string detail = tierReport(game);
    if (detail.empty()) {
        return head;
    }
    return head + "\n" + detail;
}

}  // namespace app
