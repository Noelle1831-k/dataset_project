#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::evaluate_metrics(const vector<Route> &routes) {
    Stats stats;
    stats.count = static_cast<i64>(routes.size());
    vector<i64> minutes;
    for (const Route &route : routes) {
        stats.total_minutes += route.minutes;
        stats.total_km += route.km;
        stats.total_cost += route.cost;
        minutes.push_back(route.minutes);
    }
    sort(minutes.begin(), minutes.end());
    if (stats.count > 0) {
        stats.mean_minutes = stats.total_minutes / stats.count;
        if (stats.count % 2 == 1) {
            stats.median_minutes = minutes[static_cast<size_t>(stats.count / 2)];
        } else {
            i64 left = minutes[static_cast<size_t>(stats.count / 2 - 1)];
            i64 right = minutes[static_cast<size_t>(stats.count / 2)];
            stats.median_minutes = (left + right) / 2;
        }
        i64 rank = (9 * stats.count + 9) / 10 - 1;
        rank = max<i64>(0, min<i64>(rank, stats.count - 1));
        stats.p90_minutes = minutes[static_cast<size_t>(rank)];
        stats.min_minutes = minutes.front();
        stats.max_minutes = minutes.back();
    }
    return stats;
}

string engine::render_route(const string &prefix, const Route &route) {
    return prefix + " id=" + route.id + " from=" + route.src + " to=" + route.dst +
           " mode=" + route.mode + " minutes=" + to_string(route.minutes) +
           " km=" + to_string(route.km) + " cost=" + to_string(route.cost) +
           " safety=" + to_string(route.safety);
}

string engine::render_stats(const vector<Route> &routes) {
    Stats stats = evaluate_metrics(routes);
    return "STATS count=" + to_string(stats.count) +
           " total_minutes=" + to_string(stats.total_minutes) +
           " total_km=" + to_string(stats.total_km) +
           " total_cost=" + to_string(stats.total_cost) +
           " mean_minutes=" + to_string(stats.mean_minutes) +
           " median_minutes=" + to_string(stats.median_minutes) +
           " p90_minutes=" + to_string(stats.p90_minutes) +
           " min_minutes=" + to_string(stats.min_minutes) +
           " max_minutes=" + to_string(stats.max_minutes);
}

vector<string> engine::render_plan(const string &src, const string &dst,
                                   const vector<Route> &legs) {
    Stats stats = evaluate_metrics(legs);
    vector<string> lines;
    lines.push_back("OK PLAN from=" + src + " to=" + dst +
                    " minutes=" + to_string(stats.total_minutes) +
                    " km=" + to_string(stats.total_km) +
                    " cost=" + to_string(stats.total_cost) +
                    " hops=" + to_string(legs.size()));
    for (size_t index = 0; index < legs.size(); ++index) {
        const Route &route = legs[index];
        lines.push_back("LEG " + to_string(index + 1) + " id=" + route.id +
                        " from=" + route.src + " to=" + route.dst +
                        " mode=" + route.mode + " minutes=" + to_string(route.minutes) +
                        " km=" + to_string(route.km) + " cost=" + to_string(route.cost) +
                        " safety=" + to_string(route.safety));
    }
    lines.push_back(render_stats(legs));
    return lines;
}
