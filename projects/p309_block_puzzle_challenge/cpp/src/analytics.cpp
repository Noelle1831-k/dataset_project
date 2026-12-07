#include "app.hpp"

using namespace std;

vector<int> sorted_scores(const State &state) {
    vector<int> values;
    for (size_t i = 0; i < state.leaderboard.size(); ++i) {
        values.push_back(state.leaderboard[i].score);
    }
    sort(values.begin(), values.end());
    return values;
}

int mean_score(const vector<int> &scores) {
    int count = static_cast<int>(scores.size());
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += scores[i];
    }
    return total / count;
}

int median_score(const vector<int> &scores) {
    int count = static_cast<int>(scores.size());
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return scores[count / 2];
    }
    int left = scores[count / 2 - 1];
    int right = scores[count / 2];
    return (left + right) / 2;
}

vector<string> cmd_stats(State &state, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    vector<int> scores = sorted_scores(state);
    int games = static_cast<int>(scores.size());
    int total = 0;
    for (int i = 0; i < games; ++i) {
        total += scores[i];
    }
    int best = games > 0 ? scores[games - 1] : 0;
    int worst = games > 0 ? scores[0] : 0;
    int mean = mean_score(scores);
    int median = median_score(scores);
    char buffer[192];
    snprintf(buffer, sizeof(buffer),
             "STATS games=%d total=%d best=%d worst=%d mean=%d median=%d", games, total,
             best, worst, mean, median);
    return {string(buffer)};
}
