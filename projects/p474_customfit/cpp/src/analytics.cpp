#include "app.hpp"

#include <algorithm>
#include <map>

using namespace std;

namespace analytics {

int longest_streak(const vector<int> &days) {
    vector<int> ordered = days;
    sort(ordered.begin(), ordered.end());
    ordered.erase(unique(ordered.begin(), ordered.end()), ordered.end());
    int longest = 0;
    int current = 0;
    bool has_previous = false;
    int previous = 0;
    for (int day : ordered) {
        if (has_previous && day == previous + 1) {
            current += 1;
        } else {
            current = 1;
        }
        if (current > longest) {
            longest = current;
        }
        previous = day;
        has_previous = true;
    }
    return longest;
}

void favorite_exercise(const vector<Log> &logs, string &eid, int &minutes) {
    map<string, int> totals;
    for (const Log &log : logs) {
        totals[log.eid] += log.minutes;
    }
    eid = "-";
    minutes = 0;
    for (const auto &entry : totals) {
        if (entry.second > minutes) {
            eid = entry.first;
            minutes = entry.second;
        }
    }
}

Stats compute_stats(Store &store, const string &uid) {
    Stats stats;
    stats.uid = uid;
    vector<Log> logs = query::collect_for_user(store, uid);
    stats.sessions = static_cast<int>(logs.size());
    vector<int> days;
    for (const Log &log : logs) {
        stats.total += log.minutes;
        bool seen = false;
        for (int existing : days) {
            if (existing == log.day) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            days.push_back(log.day);
        }
        string category = query::category_of(store, log.eid);
        if (category == "strength") {
            stats.cat_strength += 1;
        } else if (category == "cardio") {
            stats.cat_cardio += 1;
        } else if (category == "mobility") {
            stats.cat_mobility += 1;
        }
    }
    stats.average = stats.sessions > 0 ? stats.total / stats.sessions : 0;
    stats.streak = longest_streak(days);
    stats.active_days = static_cast<int>(days.size());
    favorite_exercise(logs, stats.favorite_eid, stats.favorite_minutes);
    return stats;
}

}
