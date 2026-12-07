#include "app.hpp"

#include <map>
#include <string>
#include <vector>

using namespace std;

static int mean_of(const vector<int> &values) {
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    if (values.empty()) {
        return 0;
    }
    return total / static_cast<int>(values.size());
}

static string dominant_theme(const map<string, int> &counts) {
    string best = "";
    int best_count = 0;
    for (map<string, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        int count = it->second;
        if (count > best_count) {
            best = it->first;
            best_count = count;
        }
    }
    if (best_count == 0) {
        return "-";
    }
    return best;
}

vector<string> cmd_stats(const Store &store) {
    vector<string> lines;
    map<string, int> counts;
    vector<int> ratings;
    vector<int> complexities;
    vector<int> durations;
    for (size_t i = 0; i < store.games.size(); i += 1) {
        const Game &game = store.games[i];
        counts[game.theme] += 1;
        ratings.push_back(game.rating);
        complexities.push_back(game.cx);
        durations.push_back(game.dur);
    }
    lines.push_back("STATS games=" + to_string(store.games.size()) + " adds=" +
                    to_string(store.adds) + " undos=" + to_string(store.undos) + " themes=" +
                    to_string(counts.size()) + " avg_rating=" + to_string(mean_of(ratings)) +
                    " avg_cx=" + to_string(mean_of(complexities)) + " avg_dur=" +
                    to_string(mean_of(durations)) + " top=" + dominant_theme(counts));
    return lines;
}
