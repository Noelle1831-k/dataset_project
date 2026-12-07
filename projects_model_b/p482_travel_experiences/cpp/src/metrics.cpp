#include "common.hpp"

namespace engine {

using namespace std;

i64 median_cost(const vector<i64> &costs) {
    if (costs.empty()) {
        return 0;
    }
    vector<i64> ordered = costs;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    if (size % 2 == 1) {
        return ordered[size / 2];
    }
    i64 left = ordered[size / 2 - 1];
    i64 right = ordered[size / 2];
    return (left + right) / 2;
}

i64 percentile_cost(const vector<i64> &costs, int percent) {
    if (costs.empty()) {
        return 0;
    }
    vector<i64> ordered = costs;
    sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    size_t index = ((size - 1) * static_cast<size_t>(percent)) / 100;
    return ordered[index];
}

ReportStats compute_report(const vector<Experience> &entries) {
    if (entries.empty()) {
        throw Fault("EMPTY");
    }
    ReportStats stats;
    stats.count = static_cast<i64>(entries.size());
    vector<i64> costs;
    i64 rating_sum = 0;
    for (const auto &exp : entries) {
        stats.cost += exp.cost;
        stats.revenue += exp.revenue;
        stats.slots += exp.slots;
        stats.capacity += exp.slots + exp.bookings;
        rating_sum += exp.rating_bp();
        costs.push_back(exp.cost);
        if (exp.status == "active") {
            stats.active += 1;
        } else if (exp.status == "paused") {
            stats.paused += 1;
        }
    }
    stats.mean_cost = stats.cost / stats.count;
    stats.median_cost = median_cost(costs);
    stats.p90_cost = percentile_cost(costs, 90);
    stats.mean_rating_bp = rating_sum / stats.count;
    for (const auto &exp : entries) {
        if (exp.cost > stats.mean_cost * 2) {
            stats.outliers += 1;
        }
    }
    return stats;
}

vector<string> render_report(const vector<Experience> &entries) {
    ReportStats stats = compute_report(entries);
    return {"REPORT count=" + to_string(stats.count) +
            " active=" + to_string(stats.active) +
            " paused=" + to_string(stats.paused) +
            " slots=" + to_string(stats.slots) +
            " capacity=" + to_string(stats.capacity) +
            " cost=" + to_string(stats.cost) +
            " revenue=" + to_string(stats.revenue) +
            " mean_cost=" + to_string(stats.mean_cost) +
            " median_cost=" + to_string(stats.median_cost) +
            " p90_cost=" + to_string(stats.p90_cost) +
            " mean_rating_bp=" + to_string(stats.mean_rating_bp) +
            " outliers=" + to_string(stats.outliers)};
}

}  // namespace engine
