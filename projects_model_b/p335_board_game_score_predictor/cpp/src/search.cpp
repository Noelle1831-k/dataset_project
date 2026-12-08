#include "common.hpp"

using namespace std;
using namespace engine;

vector<i64> engine::range_scores(const Registry &registry, const string &game_code,
                                 i64 low, i64 high) {
    vector<i64> selected;
    for (i64 score : registry.scores_for(game_code)) {
        if (score >= low && score <= high) {
            selected.push_back(score);
        }
    }
    return selected;
}

vector<RankedPlayer> engine::rank_players(const Registry &registry,
                                          const string &game_code) {
    vector<RankedPlayer> ranking;
    for (const Player &player : registry.players_for_game(game_code)) {
        RankedPlayer entry;
        entry.player_id = player.player_id;
        entry.score = projection(player, 4);
        ranking.push_back(entry);
    }
    sort(ranking.begin(), ranking.end(), [](const RankedPlayer &left,
                                            const RankedPlayer &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.player_id < right.player_id;
    });
    return ranking;
}

vector<RankedPlayer> engine::top_k(const vector<RankedPlayer> &ranking, i64 limit) {
    if (limit < 1) {
        return vector<RankedPlayer>();
    }
    size_t count = static_cast<size_t>(limit);
    if (count > ranking.size()) {
        count = ranking.size();
    }
    return vector<RankedPlayer>(ranking.begin(), ranking.begin() + count);
}

vector<string> engine::build_leaderboard(const Registry &registry,
                                         const string &game_code, i64 limit) {
    vector<RankedPlayer> selected = top_k(rank_players(registry, game_code), limit);
    vector<string> lines;
    lines.push_back("LEADERBOARD " + game_code + " " + to_string(selected.size()));
    for (size_t index = 0; index < selected.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " " +
                        selected[index].player_id + " " +
                        to_string(selected[index].score));
    }
    return lines;
}
