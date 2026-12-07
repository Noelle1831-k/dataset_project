#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::integer_median(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t n = ordered.size();
    if (n % 2 == 1) return ordered[n / 2];
    return (ordered[n / 2 - 1] + ordered[n / 2]) / 2;
}

Stats engine::compute_stats(const Dataset &dataset) {
    Stats stats;
    stats.n = static_cast<int>(dataset.values.size());
    i64 total = 0;
    for (i64 value : dataset.values) total += value;
    stats.mean = total / stats.n;
    stats.median = integer_median(dataset.values);
    vector<i64> deviations;
    for (i64 value : dataset.values) deviations.push_back(llabs(value - stats.median));
    stats.mad = integer_median(deviations);
    stats.threshold = threshold_for(dataset.sensitivity);
    int anomalies = 0;
    for (i64 deviation : deviations) {
        const i64 raw = deviation * 10000 / (stats.mad + 1);
        const int score = static_cast<int>(min<i64>(10000, raw));
        stats.scores.push_back(score);
        if (score >= stats.threshold) anomalies += 1;
    }
    stats.anomalies = anomalies;
    stats.rate = anomalies * 10000 / stats.n;
    stats.maxScore = *max_element(stats.scores.begin(), stats.scores.end());
    stats.status = classify(stats.maxScore, dataset.sensitivity);
    return stats;
}

vector<string> engine::format_report(const Dataset &dataset, const Stats &stats) {
    ostringstream summary;
    summary << "REPORT id=" << dataset.ident << " n=" << stats.n
            << " mean=" << stats.mean << " median=" << stats.median
            << " mad=" << stats.mad << " threshold=" << stats.threshold
            << " anomalies=" << stats.anomalies << " rate=" << stats.rate
            << " max_score=" << stats.maxScore << " status=" << stats.status;
    vector<string> lines{summary.str()};
    for (size_t index = 0; index < dataset.values.size(); ++index) {
        ostringstream point;
        point << "POINT index=" << index << " value=" << dataset.values[index]
              << " score=" << stats.scores[index]
              << " status=" << classify(stats.scores[index], dataset.sensitivity);
        lines.push_back(point.str());
    }
    return lines;
}

string engine::format_filter_row(const Dataset &dataset, const Stats &stats) {
    ostringstream line;
    line << "FILTER id=" << dataset.ident << " name=" << dataset.name
         << " n=" << stats.n << " max_score=" << stats.maxScore
         << " rate=" << stats.rate << " anomalies=" << stats.anomalies
         << " status=" << stats.status;
    return line.str();
}

int engine::metric_value(const Stats &stats, const string &mode) {
    if (mode == "rate") return stats.rate;
    if (mode == "anomalies") return stats.anomalies;
    return stats.maxScore;
}

string engine::format_rank_row(int position, const Dataset &dataset, const Stats &stats,
                               const string &mode) {
    ostringstream line;
    line << "RANK position=" << position << " id=" << dataset.ident
         << " name=" << dataset.name << " by=" << mode
         << " value=" << metric_value(stats, mode);
    return line.str();
}
