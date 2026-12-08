#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::calculate(const vector<Trip> &trips) {
    Stats stats;
    stats.count = static_cast<i64>(trips.size());
    vector<i64> costs;
    vector<i64> durations;
    for (const Trip &trip : trips) {
        stats.total_distance_m += trip.distance_m;
        stats.total_duration_min += trip.duration_min;
        stats.total_cost_cents += trip.cost_cents;
        costs.push_back(trip.cost_cents);
        durations.push_back(trip.duration_min);
        if (trip.mode == "bus") {
            stats.bus += 1;
        } else if (trip.mode == "car") {
            stats.car += 1;
        } else if (trip.mode == "rail") {
            stats.rail += 1;
        } else {
            stats.walk += 1;
        }
    }
    if (stats.count > 0) {
        stats.mean_cost_cents = stats.total_cost_cents / stats.count;
        sort(costs.begin(), costs.end());
        stats.median_cost_cents = costs[static_cast<size_t>((stats.count - 1) / 2)];
        sort(durations.begin(), durations.end());
        const i64 index = ((9 * stats.count + 9) / 10) - 1;
        stats.p90_duration_min = durations[static_cast<size_t>(index)];
        for (i64 cost : costs) {
            if (cost > 2 * stats.mean_cost_cents) {
                stats.outliers += 1;
            }
        }
    }
    return stats;
}

vector<string> engine::format_filter(const vector<Trip> &trips) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(trips.size()));
    for (const Trip &trip : trips) {
        ostringstream out;
        out << "TRIP id=" << trip.id << " mode=" << trip.mode
            << " origin=" << trip.origin << " destination=" << trip.destination
            << " distance_m=" << trip.distance_m << " duration_min=" << trip.duration_min
            << " cost_cents=" << trip.cost_cents << " seats=" << trip.seats;
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> engine::format_plan(const Trip &trip, i64 score) {
    ostringstream out;
    out << "PLAN id=" << trip.id << " score=" << score << " mode=" << trip.mode
        << " duration_min=" << trip.duration_min << " cost_cents=" << trip.cost_cents;
    return {out.str()};
}

vector<string> engine::format_report(const vector<Trip> &trips) {
    const Stats stats = calculate(trips);
    const vector<pair<string, i64>> fields{
        {"count", stats.count},
        {"total_distance_m", stats.total_distance_m},
        {"total_duration_min", stats.total_duration_min},
        {"total_cost_cents", stats.total_cost_cents},
        {"mean_cost_cents", stats.mean_cost_cents},
        {"median_cost_cents", stats.median_cost_cents},
        {"p90_duration_min", stats.p90_duration_min},
        {"outliers", stats.outliers},
        {"bus", stats.bus},
        {"car", stats.car},
        {"rail", stats.rail},
        {"walk", stats.walk},
    };
    ostringstream out;
    out << "REPORT";
    for (const auto &field : fields) {
        out << ' ' << field.first << '=' << field.second;
    }
    return {out.str()};
}
