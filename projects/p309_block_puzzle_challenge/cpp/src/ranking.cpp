#include "app.hpp"

using namespace std;

bool rank_compare(const ScoreEntry &left, const ScoreEntry &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.steps != right.steps) {
        return left.steps > right.steps;
    }
    return left.game < right.game;
}

vector<ScoreEntry> ranked_entries(const State &state) {
    vector<ScoreEntry> ordered = state.leaderboard;
    sort(ordered.begin(), ordered.end(), rank_compare);
    return ordered;
}

vector<string> cmd_scores(State &state, const vector<string> &args) {
    if (args.size() > 1) {
        return {"ERR ARGS"};
    }
    int limit = 5;
    if (args.size() == 1) {
        int value = 0;
        if (!parse_int(args[0], value)) {
            return {"ERR ARGS"};
        }
        if (value < 1 || value > 20) {
            return {"ERR RANGE"};
        }
        limit = value;
    }
    vector<ScoreEntry> ordered = ranked_entries(state);
    vector<string> lines;
    int pos = 0;
    while (pos < static_cast<int>(ordered.size()) && pos < limit) {
        const ScoreEntry &entry = ordered[pos];
        char buffer[96];
        snprintf(buffer, sizeof(buffer), "RANK %d %d %d %d", pos + 1, entry.game,
                 entry.score, entry.steps);
        lines.push_back(string(buffer));
        pos += 1;
    }
    lines.push_back("TOTAL " + to_string(ordered.size()));
    return lines;
}
