#include "common.hpp"

using namespace std;

namespace engine {

Totals match_totals(const Match& match) {
    Totals totals;
    totals.goals = match.stats[0].goals + match.stats[1].goals;
    totals.shots = match.stats[0].shots + match.stats[1].shots;
    i64 passes = match.stats[0].passes + match.stats[1].passes;
    i64 completed = match.stats[0].completed + match.stats[1].completed;
    totals.acc = passes == 0 ? 0 : completed * 10000 / passes;
    totals.pts = match.score[0] + match.score[1];
    return totals;
}

bool valid_sort_key(const string& key) {
    return key == "pts" || key == "goals" || key == "shots" || key == "acc";
}

vector<const Match*> rank_matches(const vector<const Match*>& matches,
                                  const string& key, size_t limit) {
    vector<const Match*> ordered = matches;
    sort(ordered.begin(), ordered.end(),
         [&key](const Match* left, const Match* right) {
             Totals left_totals = match_totals(*left);
             Totals right_totals = match_totals(*right);
             i64 left_value = key == "pts" ? left_totals.pts
                            : key == "goals" ? left_totals.goals
                            : key == "shots" ? left_totals.shots
                            : left_totals.acc;
             i64 right_value = key == "pts" ? right_totals.pts
                             : key == "goals" ? right_totals.goals
                             : key == "shots" ? right_totals.shots
                             : right_totals.acc;
             if (left_value != right_value) {
                 return left_value > right_value;
             }
             if (left_totals.goals != right_totals.goals) {
                 return left_totals.goals > right_totals.goals;
             }
             return left->mid < right->mid;
         });
    if (ordered.size() > limit) {
        ordered.resize(limit);
    }
    return ordered;
}

vector<string> leaderboard_lines(const vector<const Match*>& matches,
                                const string& key, size_t limit) {
    vector<const Match*> chosen = rank_matches(matches, key, limit);
    vector<string> lines;
    lines.push_back("LEADERBOARD n=" + to_string(chosen.size()) + " sort=" + key);
    for (size_t i = 0; i < chosen.size(); ++i) {
        Totals totals = match_totals(*chosen[i]);
        lines.push_back("RANK " + to_string(i + 1) + " " + chosen[i]->mid +
                        " pts=" + to_string(totals.pts) +
                        " goals=" + to_string(totals.goals) +
                        " shots=" + to_string(totals.shots) +
                        " acc=" + to_string(totals.acc));
    }
    return lines;
}

}  // namespace engine
