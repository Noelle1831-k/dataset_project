#include "common.hpp"

using namespace std;
using namespace engine;

Metrics engine::summarize(const vector<Route> &routes) {
    Metrics out;
    if (routes.empty()) {
        return out;
    }
    vector<i64> minutes;
    vector<i64> scores;
    for (const Route &route : routes) {
        minutes.push_back(travel_minutes(route));
        scores.push_back(route_score(route));
    }
    sort(minutes.begin(), minutes.end());
    i64 total = 0;
    i64 cost_total = 0;
    for (const Route &route : routes) {
        cost_total += route.cost;
    }
    for (i64 value : minutes) {
        total += value;
    }
    out.count = static_cast<i64>(minutes.size());
    out.minutes_total = total;
    out.minutes_mean = total / out.count;
    out.minutes_median = minutes[static_cast<size_t>((out.count - 1) / 2)];
    out.minutes_p95 = minutes[static_cast<size_t>((95 * (out.count - 1)) / 100)];
    out.cost_total = cost_total;
    out.score_min = *min_element(scores.begin(), scores.end());
    out.score_max = *max_element(scores.begin(), scores.end());
    for (const string mode : {"WALK", "BUS", "CAR"}) {
        ModeStats stats;
        stats.mode = mode;
        for (const Route &route : routes) {
            if (route.mode == mode) {
                stats.count += 1;
                stats.minutes += travel_minutes(route);
                stats.cost += route.cost;
            }
        }
        if (stats.count > 0) {
            out.by_mode.push_back(stats);
        }
    }
    return out;
}

string engine::render_report(const vector<Route> &routes) {
    Metrics stats = summarize(routes);
    string text = "REPORT count=" + to_string(stats.count) +
                  " minutes_total=" + to_string(stats.minutes_total) +
                  " minutes_mean=" + to_string(stats.minutes_mean) +
                  " minutes_median=" + to_string(stats.minutes_median) +
                  " minutes_p95=" + to_string(stats.minutes_p95) +
                  " cost_total=" + to_string(stats.cost_total) +
                  " score_min=" + to_string(stats.score_min) +
                  " score_max=" + to_string(stats.score_max);
    for (const ModeStats &entry : stats.by_mode) {
        text += "\nMODE " + entry.mode + " count=" + to_string(entry.count) +
                " minutes=" + to_string(entry.minutes) +
                " cost=" + to_string(entry.cost);
    }
    return text;
}
