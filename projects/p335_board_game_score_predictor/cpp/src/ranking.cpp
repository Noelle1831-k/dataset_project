#include "app.hpp"

#include <algorithm>

int weighted_value(const Player &player) {
    return (player.skill * 3 + player.form * 2 + player.exp * 1) / 10;
}

int bias_of(const Player &player) {
    if (player.games <= 0) {
        return 0;
    }
    int raw = trunc_div(player.residual, player.games);
    return clamp_int(raw, -100, 100);
}

int predict_score(const Player &player, const std::string &gtype, int count) {
    int score = game_base(gtype) + weighted_value(player);
    score += strategy_bonus(player.strategy);
    score += bias_of(player);
    if (count > 2) {
        score -= 20 * (count - 2);
    }
    return clamp_int(score, 0, 1000);
}

bool rank_less(const Scored &left, const Scored &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.player.pid < right.player.pid;
}

std::vector<Scored> rank_players(const std::vector<Player> &players,
                                 const std::string &gtype, int count) {
    std::vector<Scored> scored;
    for (size_t index = 0; index < players.size(); ++index) {
        Scored entry;
        entry.player = players[index];
        entry.score = predict_score(entry.player, gtype, count);
        scored.push_back(entry);
    }
    std::sort(scored.begin(), scored.end(), rank_less);
    return scored;
}

std::vector<std::string> render_ranking(const std::vector<Scored> &scored,
                                        const std::string &gtype) {
    std::vector<std::string> lines;
    int rank = 1;
    for (size_t index = 0; index < scored.size(); ++index) {
        const Scored &entry = scored[index];
        std::string line = "RANK " + std::to_string(rank);
        line += " " + std::to_string(entry.player.pid);
        line += " " + entry.player.name;
        line += " " + std::to_string(entry.score);
        lines.push_back(line);
        rank += 1;
    }
    lines.push_back("PREDICT count=" + std::to_string(scored.size()) +
                    " type=" + gtype);
    return lines;
}

int best_player(const Store &store, const std::string &gtype) {
    if (store.players.empty()) {
        return 0;
    }
    std::vector<Scored> scored = rank_players(store.players, gtype,
                                              player_count(store));
    return scored[0].player.pid;
}
