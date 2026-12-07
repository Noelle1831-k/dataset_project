#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::summarize(const vector<const Racer *> &racers) {
    Stats summary;
    vector<i64> values;
    values.reserve(racers.size());
    for (const Racer *racer : racers) {
        values.push_back(racer->distance);
        if (racer->status == "READY") {
            ++summary.ready;
        } else if (racer->status == "ACTIVE") {
            ++summary.active;
        } else if (racer->status == "LOW") {
            ++summary.low;
        } else if (racer->status == "FINISHED") {
            ++summary.finished;
        }
    }
    summary.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return summary;
    }
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    summary.mean = total / summary.count;
    summary.median = values[static_cast<size_t>((summary.count - 1) / 2)];
    summary.minimum = values.front();
    summary.maximum = values.back();
    return summary;
}

string engine::render_stats(const Stats &summary) {
    return "STATS count=" + to_string(summary.count) +
           " mean=" + to_string(summary.mean) +
           " median=" + to_string(summary.median) +
           " min=" + to_string(summary.minimum) +
           " max=" + to_string(summary.maximum) +
           " ready=" + to_string(summary.ready) +
           " active=" + to_string(summary.active) +
           " low=" + to_string(summary.low) +
           " finished=" + to_string(summary.finished);
}
