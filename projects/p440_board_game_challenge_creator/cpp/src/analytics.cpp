#include "app.hpp"

using namespace std;

void collect_totals(const Challenge &challenge, int &total_score,
    int &total_spend, int &valid_count, int &best, int &worst) {
    total_score = 0;
    total_spend = 0;
    valid_count = 0;
    best = 0;
    worst = 0;
    for (size_t i = 0; i < challenge.play_order.size(); i += 1) {
        Play play = challenge.plays.at(challenge.play_order[i]);
        total_score += play.total;
        total_spend += play.spend;
        if (play.valid == 1) {
            valid_count += 1;
        }
        if (i == 0 || play.total > best) {
            best = play.total;
        }
        if (i == 0 || play.total < worst) {
            worst = play.total;
        }
    }
}

vector<string> stats_lines(const Challenge &challenge) {
    int plays = static_cast<int>(challenge.play_order.size());
    int total_score;
    int total_spend;
    int valid_count;
    int best;
    int worst;
    collect_totals(challenge, total_score, total_spend, valid_count, best, worst);
    int avg_total = 0;
    int avg_spend = 0;
    if (plays > 0) {
        avg_total = total_score / plays;
        avg_spend = total_spend / plays;
    }
    int required_count = 0;
    for (size_t i = 0; i < challenge.mission_order.size(); i += 1) {
        required_count += challenge.missions.at(challenge.mission_order[i]).required;
    }
    string line = "STATS " + challenge.id + " " + to_string(plays) + " " +
        to_string(valid_count) + " " + to_string(avg_total) + " " +
        to_string(avg_spend) + " " + to_string(best) + " " + to_string(worst) + " " +
        to_string(challenge.mission_order.size()) + " " + to_string(required_count);
    return vector<string>(1, line);
}
