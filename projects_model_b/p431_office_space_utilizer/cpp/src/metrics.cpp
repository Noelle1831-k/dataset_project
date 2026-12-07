#include "common.hpp"
using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(const vector<Workspace> &records) {
    for (const Workspace &workspace : records) {
        values_.push_back(utilization_bps(workspace));
    }
    sort(values_.begin(), values_.end());
}

i64 MetricsCalculator::mean_bps() const {
    if (values_.empty()) return 0;
    i64 total = 0;
    for (i64 value : values_) total += value;
    return total / static_cast<i64>(values_.size());
}

i64 MetricsCalculator::median_bps() const {
    if (values_.empty()) return 0;
    return values_[(values_.size() - 1) / 2];
}

i64 MetricsCalculator::p90_bps() const {
    if (values_.empty()) return 0;
    return values_[(9 * values_.size() - 1) / 10];
}

pair<i64, i64> MetricsCalculator::alerts() const {
    i64 over = 0;
    i64 under = 0;
    for (i64 value : values_) {
        if (value >= OVER_UTIL) over += 1;
        else if (value < UNDER_UTIL) under += 1;
    }
    return {over, under};
}

string MetricsCalculator::render_report(const Totals &totals) const {
    i64 utilization = totals.seats > 0 ? totals.occupied * 10000 / totals.seats : 0;
    pair<i64, i64> alert = alerts();
    return "OK REPORT count=" + to_string(totals.count) +
           " seats=" + to_string(totals.seats) +
           " occupied=" + to_string(totals.occupied) +
           " utilization_bps=" + to_string(utilization) +
           " mean_bps=" + to_string(mean_bps()) +
           " median_bps=" + to_string(median_bps()) +
           " p90_bps=" + to_string(p90_bps()) +
           " over=" + to_string(alert.first) +
           " under=" + to_string(alert.second);
}
