#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 nearest_rank(const vector<i64>& values, i64 numerator, i64 denominator) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 size = static_cast<i64>(ordered.size());
    i64 rank = (size * numerator + denominator - 1) / denominator;
    if (rank < 1) {
        rank = 1;
    }
    return ordered[static_cast<size_t>(rank - 1)];
}

}  // namespace

Metrics evaluate_metrics(const vector<Player>& players) {
    Metrics metrics;
    if (players.empty()) {
        return metrics;
    }
    i64 total = 0;
    i64 top = 0;
    vector<i64> scores;
    for (const Player& player : players) {
        total += player.score;
        scores.push_back(player.score);
        if (player.score > top) {
            top = player.score;
        }
    }
    i64 size = static_cast<i64>(players.size());
    metrics.mean_score = total / size;
    sort(scores.begin(), scores.end());
    i64 middle = size / 2;
    if (size % 2 == 1) {
        metrics.median_score = scores[static_cast<size_t>(middle)];
    } else {
        metrics.median_score = (scores[static_cast<size_t>(middle - 1)]
                                + scores[static_cast<size_t>(middle)]) / 2;
    }
    metrics.p90_score = nearest_rank(scores, 9, 10);
    metrics.top_score = top;
    return metrics;
}

string render_player(const Player& player) {
    return "REPORT id=" + player.pid + " role=" + player.role + " hp="
        + to_string(player.hp) + " max=" + to_string(player.max_hp) + " atk="
        + to_string(player.atk) + " def=" + to_string(player.defense)
        + " item=" + player.item + " score=" + to_string(player.score)
        + " wins=" + to_string(player.wins) + " losses="
        + to_string(player.losses) + " kos=" + to_string(player.kos);
}

string render_row(size_t index, const Player& player) {
    return "ROW pos=" + to_string(index) + " id=" + player.pid + " role="
        + player.role + " hp=" + to_string(player.hp) + " score="
        + to_string(player.score) + " kos=" + to_string(player.kos)
        + " item=" + player.item;
}

string render_rank(size_t index, const Player& player) {
    return "RANK rank=" + to_string(index) + " id=" + player.pid + " score="
        + to_string(player.score) + " kos=" + to_string(player.kos)
        + " wins=" + to_string(player.wins) + " losses="
        + to_string(player.losses);
}

}  // namespace engine
