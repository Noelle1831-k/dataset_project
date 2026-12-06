#include "app.hpp"

vector<string> stats_lines(const Game &game) {
    int filled = filled_count(game);
    int average = game.moves > 0 ? game.score / game.moves : 0;
    map<int, int> counts = color_counts(game);
    vector<pair<int, int>> ordered;
    for (map<int, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        ordered.push_back(make_pair(it->first, it->second));
    }
    sort(ordered.begin(), ordered.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    vector<string> lines;
    lines.push_back("STATS score=" + to_string(game.score) + " moves=" + to_string(game.moves) +
        " adds=" + to_string(game.adds) + " links=" + to_string(game.links) + " filled=" +
        to_string(filled) + " empty=" + to_string(empty_count(game)) + " colors=" +
        to_string(static_cast<int>(counts.size())) + " avg_gain=" + to_string(average));
    for (size_t i = 0; i < ordered.size(); i += 1) {
        int color = ordered[i].first;
        int count = ordered[i].second;
        int share = filled > 0 ? count * 10000 / filled : 0;
        lines.push_back("HIST " + to_string(color) + " " + to_string(count) + " " + to_string(share));
    }
    return lines;
}

vector<string> handle_stats(const Game &game, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return vector<string>{fail_code("ARGS")};
    }
    if (!game.initialized) {
        return vector<string>{fail_code("NOSTATE")};
    }
    return stats_lines(game);
}
