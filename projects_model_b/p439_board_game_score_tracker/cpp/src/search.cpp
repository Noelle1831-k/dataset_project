#include "common.hpp"

using namespace std;

namespace engine {

bool compare_ranking(const Player& left, const Player& right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.pid < right.pid;
}

vector<string> filter_players(const Registry& registry, const vector<string>& tokens) {
    expect_arity(tokens, 3, 3);
    string game = decode_game(tokens[1]);
    i64 floor = parse_int(tokens[2], -10000, 10000, "min_score");
    vector<Player> rows;
    for (const Player& player : registry.game_players(game)) {
        if (player.score >= floor) {
            rows.push_back(player);
        }
    }
    sort(rows.begin(), rows.end(), compare_ranking);
    vector<string> lines;
    lines.push_back("OK FILTER game=" + game + " min_score=" + to_string(floor) +
                    " count=" + to_string(rows.size()));
    for (const Player& player : rows) {
        lines.push_back("ROW id=" + to_string(player.pid) + " name=" + player.name +
                        " score=" + to_string(player.score) + " plays=" +
                        to_string(player.plays));
    }
    return lines;
}

vector<string> leaderboard(const Registry& registry, const vector<string>& tokens) {
    expect_arity(tokens, 3, 3);
    string game = decode_game(tokens[1]);
    i64 depth = decode_limit(tokens[2], 1, 50, "k");
    vector<Player> rows = registry.game_players(game);
    sort(rows.begin(), rows.end(), compare_ranking);
    if (static_cast<i64>(rows.size()) > depth) {
        rows.resize(static_cast<size_t>(depth));
    }
    vector<string> lines;
    lines.push_back("OK LEADERBOARD game=" + game + " top=" + to_string(depth) +
                    " count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" +
                        to_string(rows[index].pid) + " score=" + to_string(rows[index].score) +
                        " plays=" + to_string(rows[index].plays));
    }
    return lines;
}

}  // namespace engine
