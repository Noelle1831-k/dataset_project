#include "app.hpp"
#include <algorithm>
#include <set>
using namespace std;

vector<string> query_goal(State &state, int gid, int low, int high) {
    Goal *goal = find_goal(state, gid);
    vector<const Session *> selected;
    for (const auto &session : state.sessions) {
        if (session.gid == gid && low <= session.day && session.day <= high) {
            selected.push_back(&session);
        }
    }
    sort(selected.begin(), selected.end(), [](const Session *left, const Session *right) {
        if (left->day != right->day) {
            return left->day < right->day;
        }
        return left->id < right->id;
    });
    vector<string> lines;
    long long total = 0;
    int low_min = 0;
    int high_min = 0;
    set<int> days;
    for (const Session *session : selected) {
        lines.push_back("SESSION " + to_string(session->id) + " " + to_string(session->day)
            + " " + to_string(session->minutes));
        total += session->minutes;
        days.insert(session->day);
        if (low_min == 0 || session->minutes < low_min) {
            low_min = session->minutes;
        }
        if (session->minutes > high_min) {
            high_min = session->minutes;
        }
    }
    lines.push_back("SESSIONS " + to_string(selected.size()) + " " + to_string(total) + " "
        + to_string(days.size()) + " " + to_string(low_min) + " " + to_string(high_min));
    lines.push_back("PROGRESS " + to_string(progress_bps(all_minutes(state, gid), goal->target)));
    pair<int, int> average = word_average(state, gid);
    lines.push_back("WORDS " + to_string(average.first) + " " + to_string(average.second));
    return lines;
}
