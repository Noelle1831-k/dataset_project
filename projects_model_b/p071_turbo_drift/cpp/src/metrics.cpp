#include "common.hpp"
using namespace std;
using namespace engine;

static i64 percentile_value(const vector<i64> &values, i64 pct) {
    if (values.empty()) return 0;
    size_t index = static_cast<size_t>(((static_cast<i64>(values.size()) - 1) * pct) / 100);
    return values[index];
}

static i64 median_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

Metrics engine::evaluate_metrics(const vector<Car> &cars, i64 run_count) {
    vector<i64> values;
    for (const Car &car : cars) values.push_back(car.best);
    sort(values.begin(), values.end());
    i64 total = 0;
    i64 alerts = 0;
    for (i64 value : values) total += value;
    for (const Car &car : cars) if (car.alert) alerts += 1;
    Metrics stats;
    stats.cars = static_cast<i64>(cars.size());
    stats.runs = run_count;
    stats.best = values.empty() ? 0 : values.back();
    stats.total = total;
    stats.mean = values.empty() ? 0 : total / static_cast<i64>(values.size());
    stats.median = median_value(values);
    stats.p90 = percentile_value(values, 90);
    stats.alerts = alerts;
    return stats;
}

string engine::render_report(const Metrics &stats) {
    ostringstream out;
    out << "REPORT cars=" << stats.cars << " runs=" << stats.runs
        << " best=" << stats.best << " total=" << stats.total
        << " mean=" << stats.mean << " median=" << stats.median
        << " p90=" << stats.p90 << " alerts=" << stats.alerts;
    return out.str();
}

string engine::render_rank(const RankRow &row) {
    ostringstream out;
    out << "RANK rank=" << row.rank << " car=" << row.car
        << " best=" << row.best << " total=" << row.total << " runs=" << row.runs;
    return out.str();
}
