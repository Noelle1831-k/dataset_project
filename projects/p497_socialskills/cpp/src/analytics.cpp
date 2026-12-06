#include "app.hpp"

long long mean_of(const vector<int> &values, int count) {
    if (count == 0) {
        return 0;
    }
    long long total = 0;
    for (int value : values) {
        total += value;
    }
    return total / count;
}

pair<long long, long long> stat_totals(const Store &store) {
    long long minutes = 0;
    long long xp = 0;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        minutes += it->second.minutes;
        xp += it->second.xp;
    }
    return make_pair(minutes, xp);
}

pair<string, long long> leader_of(const Store &store) {
    string best_id = "-";
    long long best_total = 0;
    vector<User> view = sorted_users(store);
    for (const User &user : view) {
        int total = user.total_score();
        if (total > best_total) {
            best_total = total;
            best_id = user.uid;
        }
    }
    return make_pair(best_id, best_total);
}

pair<int, int> goal_totals(const Store &store) {
    int achieved = 0;
    int defined = 0;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        achieved += ready_count(it->second);
        for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
            if (it->second.goals[skill] > 0) {
                defined += 1;
            }
        }
    }
    return make_pair(achieved, defined);
}

vector<string> stats_report(const Store &store, int history_depth) {
    vector<string> lines;
    int count = store.count();
    lines.push_back("USERS " + to_string(count));
    pair<long long, long long> totals = stat_totals(store);
    lines.push_back("MINUTES " + to_string(totals.first));
    lines.push_back("XP " + to_string(totals.second));
    pair<string, long long> leader = leader_of(store);
    lines.push_back("LEADER " + leader.first + " " + to_string(leader.second));
    vector<int> averages;
    for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
        vector<int> values;
        for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
            values.push_back(it->second.scores[skill]);
        }
        averages.push_back(static_cast<int>(mean_of(values, count)));
    }
    string avg_line = "AVG";
    for (int value : averages) {
        avg_line += " " + to_string(value);
    }
    lines.push_back(avg_line);
    pair<int, int> goals = goal_totals(store);
    lines.push_back("GOALS " + to_string(goals.first) + " " + to_string(goals.second));
    string active_line = "ACTIVE";
    for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
        active_line += " " + to_string(active_count(store, skill));
    }
    lines.push_back(active_line);
    lines.push_back("HISTORY " + to_string(history_depth));
    return lines;
}
