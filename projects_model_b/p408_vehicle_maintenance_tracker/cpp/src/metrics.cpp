#include "common.hpp"

using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(vector<i64> costs)
    : costs_(std::move(costs)), total_(0) {
    for (i64 value : costs_) {
        total_ += value;
    }
}

i64 engine::MetricsCalculator::total() const {
    return total_;
}

int engine::MetricsCalculator::count() const {
    return static_cast<int>(costs_.size());
}

i64 engine::MetricsCalculator::average() const {
    return costs_.empty() ? 0 : total_ / static_cast<i64>(costs_.size());
}

i64 engine::MetricsCalculator::median() const {
    if (costs_.empty()) {
        return 0;
    }
    vector<i64> ordered = costs_;
    sort(ordered.begin(), ordered.end());
    return ordered[static_cast<size_t>((ordered.size() - 1) / 2)];
}

i64 engine::MetricsCalculator::percentile(int percent) const {
    if (costs_.empty()) {
        return 0;
    }
    vector<i64> ordered = costs_;
    sort(ordered.begin(), ordered.end());
    const i64 rank = (static_cast<i64>(percent) * static_cast<i64>(ordered.size()) + 99) / 100;
    const size_t index = rank > 0 ? static_cast<size_t>(rank - 1) : 0;
    return ordered[index];
}

MetricsCalculator::Summary engine::MetricsCalculator::summary(int vehicle_count) const {
    return Summary{vehicle_count, count(), total_, average(), median(), percentile(90)};
}

string engine::render_summary(const MetricsCalculator::Summary& summary) {
    return "REPORT vehicles=" + to_string(summary.vehicles) +
           " services=" + to_string(summary.services) +
           " cost=" + to_string(summary.cost) +
           " avg=" + to_string(summary.avg) +
           " median=" + to_string(summary.median) +
           " p90=" + to_string(summary.p90);
}

string engine::render_rank(int position, const RankRow& row) {
    return "RANK " + to_string(position) + " id=" + row.id +
           " services=" + to_string(row.services) +
           " cost=" + to_string(row.cost);
}
