#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 engine::median_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::percentile_value(const vector<i64> &values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = static_cast<size_t>((ordered.size() - 1) * static_cast<size_t>(percent) / 100);
    return ordered[index];
}

MetricsSummary engine::evaluate_metrics(const Registry &registry) {
    MetricsSummary summary;
    summary.rivals = static_cast<i64>(registry.size());
    vector<i64> totals;
    for (const auto &entry : registry.all()) {
        if (entry.second.runs > 0) totals.push_back(entry.second.total);
    }
    summary.scored = static_cast<i64>(totals.size());
    summary.runs = registry.run_total();
    for (i64 value : totals) {
        summary.total += value;
        if (value > summary.best) summary.best = value;
    }
    summary.mean = mean_value(totals);
    summary.median = median_value(totals);
    summary.p90 = percentile_value(totals, 90);
    for (i64 value : totals) {
        if (value > 2 * summary.mean) summary.outliers += 1;
    }
    return summary;
}

string engine::render_stats(const MetricsSummary &summary) {
    return "STATS rivals=" + to_string(summary.rivals)
        + " scored=" + to_string(summary.scored)
        + " runs=" + to_string(summary.runs)
        + " total=" + to_string(summary.total)
        + " best=" + to_string(summary.best)
        + " mean=" + to_string(summary.mean)
        + " median=" + to_string(summary.median)
        + " p90=" + to_string(summary.p90)
        + " outliers=" + to_string(summary.outliers);
}

vector<string> engine::render_board(const vector<Rival> &rows, size_t eligible) {
    vector<string> lines;
    lines.push_back("BOARD count=" + to_string(rows.size())
        + " eligible=" + to_string(eligible));
    for (size_t index = 0; index < rows.size(); ++index) {
        const Rival &rival = rows[index];
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + rival.id
            + " total=" + to_string(rival.total) + " best=" + to_string(rival.best)
            + " runs=" + to_string(rival.runs));
    }
    return lines;
}
