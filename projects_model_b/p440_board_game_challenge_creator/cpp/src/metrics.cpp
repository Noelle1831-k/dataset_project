#include "common.hpp"

using namespace std;

namespace engine {

i64 score_of(const Challenge &challenge) {
    i64 need = challenge.players * 50;
    i64 fit;
    if (challenge.resources >= need) {
        fit = 50;
    } else {
        fit = (challenge.resources * 50) / need;
    }
    i64 distance = challenge.players >= 4 ? challenge.players - 4 : 4 - challenge.players;
    i64 balance = 40 - distance * 10;
    i64 targets = mission_targets(challenge);
    i64 mission = targets < 300 ? targets : 300;
    return 100 + balance + challenge.difficulty * 25 + mission + fit;
}

string tier_of(i64 score) {
    if (score >= 480) {
        return "ELITE";
    }
    if (score >= 380) {
        return "STRONG";
    }
    if (score >= 280) {
        return "BALANCED";
    }
    if (score >= 180) {
        return "FRAGILE";
    }
    return "BROKEN";
}

string alerts_of(const Challenge &challenge) {
    i64 need = challenge.players * 50;
    vector<string> alerts;
    if (challenge.players == 6 && challenge.resources < 300) {
        alerts.push_back("OVERCROWDED");
    }
    if (challenge.difficulty == 5 && challenge.players <= 2) {
        alerts.push_back("BRUTAL");
    }
    if (challenge.resources < need && mission_count(challenge) >= 3) {
        alerts.push_back("STARVED");
    }
    if (challenge.difficulty <= 1 && mission_targets(challenge) < 20) {
        alerts.push_back("TRIVIAL");
    }
    if (alerts.empty()) {
        return "NONE";
    }
    string joined;
    for (size_t i = 0; i < alerts.size(); ++i) {
        if (i > 0) {
            joined += ",";
        }
        joined += alerts[i];
    }
    return joined;
}

i64 mean_of(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 median_of(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 percentile_of(const vector<i64> &values, int percent) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(percent)) / 100;
    return ordered[index];
}

string render_row(const Challenge &challenge, i64 score) {
    return "ROW id=" + challenge.cid + " board=" + challenge.board +
           " players=" + to_string(challenge.players) +
           " difficulty=" + to_string(challenge.difficulty) +
           " resources=" + to_string(challenge.resources) +
           " missions=" + to_string(mission_count(challenge)) +
           " targets=" + to_string(mission_targets(challenge)) +
           " score=" + to_string(score) + " tier=" + tier_of(score);
}

string render_summary(const vector<i64> &scores) {
    if (scores.empty()) {
        return "SUMMARY mean=0 median=0 max=0 p90=0";
    }
    i64 top = scores[0];
    for (i64 value : scores) {
        if (value > top) {
            top = value;
        }
    }
    return "SUMMARY mean=" + to_string(mean_of(scores)) + " median=" +
           to_string(median_of(scores)) + " max=" + to_string(top) +
           " p90=" + to_string(percentile_of(scores, 90));
}

}  // namespace engine
