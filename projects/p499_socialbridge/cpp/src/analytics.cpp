#include "app.hpp"

#include <map>

using namespace std;

string top_field(State &state) {
    if (state.profiles.empty()) {
        return "none";
    }
    map<string, int> counts;
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        counts[state.profiles[i].field] += 1;
    }
    string best = "none";
    int best_count = -1;
    for (map<string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        if (it->second > best_count) {
            best = it->first;
            best_count = it->second;
        }
    }
    return best;
}

string run_stats(State &state, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    int users = static_cast<int>(state.profiles.size());
    int pros = 0;
    int students = 0;
    int score_total = 0;
    int cap_total = 0;
    for (size_t i = 0; i < state.profiles.size(); ++i) {
        const Profile &profile = state.profiles[i];
        score_total += profile.score;
        if (profile.role == "pro") {
            pros += 1;
            cap_total += profile.cap;
        } else {
            students += 1;
        }
    }
    int pending = 0;
    int accepted = 0;
    int declined = 0;
    for (size_t i = 0; i < state.requests.size(); ++i) {
        const string &status = state.requests[i].status;
        if (status == "pending") {
            pending += 1;
        } else if (status == "accepted") {
            accepted += 1;
        } else {
            declined += 1;
        }
    }
    int resolved = accepted + declined;
    int average = users > 0 ? score_total / users : 0;
    int rate = resolved > 0 ? accepted * 10000 / resolved : 0;
    int fill = cap_total > 0 ? accepted * 10000 / cap_total : 0;
    return "STATS users=" + to_string(users) +
        " pros=" + to_string(pros) +
        " students=" + to_string(students) +
        " requests=" + to_string(state.requests.size()) +
        " pending=" + to_string(pending) +
        " accepted=" + to_string(accepted) +
        " declined=" + to_string(declined) +
        " messages=" + to_string(state.messages.size()) +
        " avg_score=" + to_string(average) +
        " top_field=" + top_field(state) +
        " accept_rate=" + to_string(rate) +
        " fill=" + to_string(fill);
}
