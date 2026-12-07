#include "app.hpp"

using namespace std;

static void score_bounds(const vector<long long> &scores, long long &best,
                         long long &worst) {
    best = 0;
    worst = 0;
    if (scores.empty()) {
        return;
    }
    best = scores[0];
    worst = scores[0];
    for (size_t i = 0; i < scores.size(); ++i) {
        if (scores[i] > best) {
            best = scores[i];
        }
        if (scores[i] < worst) {
            worst = scores[i];
        }
    }
}

static long long score_mean(const vector<long long> &scores) {
    if (scores.empty()) {
        return 0;
    }
    long long total = 0;
    for (size_t i = 0; i < scores.size(); ++i) {
        total += scores[i];
    }
    return total / static_cast<long long>(scores.size());
}

string cmd_stats(Garage &garage, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARG";
    }
    vector<long long> scores;
    for (size_t i = 0; i < garage.races.size(); ++i) {
        scores.push_back(garage.races[i].score);
    }
    long long cars = 0;
    long long races = 0;
    long long upgrades = 0;
    long long feats = 0;
    garage_totals(garage, cars, races, upgrades, feats);
    long long best = 0;
    long long worst = 0;
    score_bounds(scores, best, worst);
    long long mean = score_mean(scores);
    return "STATS cars=" + to_string(cars) + " races=" + to_string(races) +
           " best=" + to_string(best) + " worst=" + to_string(worst) +
           " mean=" + to_string(mean) + " upgrades=" + to_string(upgrades) +
           " feats=" + to_string(feats);
}
