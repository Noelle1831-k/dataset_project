#include "app.hpp"

namespace app {

bool better(const Player &a, const Player &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.rolls != b.rolls) {
        return a.rolls < b.rolls;
    }
    return a.pid < b.pid;
}

std::vector<Player> rankPlayers(const std::vector<Player> &players) {
    std::vector<Player> ordered = players;
    std::stable_sort(ordered.begin(), ordered.end(), better);
    return ordered;
}

std::vector<Player> topK(const std::vector<Player> &players, int k) {
    std::vector<Player> ordered = rankPlayers(players);
    std::vector<Player> window;
    if (k <= 0) {
        return window;
    }
    for (int i = 0; i < k; i += 1) {
        if (i >= static_cast<int>(ordered.size())) {
            break;
        }
        window.push_back(ordered[static_cast<size_t>(i)]);
    }
    return window;
}

const Player *upsertBest(const Player *best, const Player &candidate) {
    if (best == NULL) {
        return &candidate;
    }
    if (better(candidate, *best)) {
        return &candidate;
    }
    return best;
}

std::string cmdRank(const Game &game, const std::vector<std::string> &args) {
    long long k = 0;
    if (args.size() == 1) {
        if (!requireRange(args[0], 1, 1000, k)) {
            return ERR_NUM;
        }
    } else if (args.size() > 1) {
        return ERR_ARGS;
    }
    std::vector<Player> shown = (k == 0) ? rankPlayers(game.players)
                                         : topK(game.players, static_cast<int>(k));
    if (shown.empty()) {
        return "OK RANK 0";
    }
    std::string out;
    int pos = 1;
    for (size_t i = 0; i < shown.size(); i += 1) {
        if (pos > 1) {
            out += "\n";
        }
        out += "RANK " + std::to_string(pos) + " " + std::to_string(shown[i].pid) +
               " " + shown[i].name + " " + std::to_string(shown[i].score);
        pos += 1;
    }
    out += "\nOK RANK " + std::to_string(shown.size());
    return out;
}

}  // namespace app
