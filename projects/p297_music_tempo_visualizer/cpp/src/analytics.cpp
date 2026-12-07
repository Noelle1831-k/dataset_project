#include "app.hpp"

using namespace std;

long long delta_total(const vector<int> &values) {
    long long total = 0;
    for (size_t i = 1; i < values.size(); i += 1) {
        long long diff = values[i] - values[i - 1];
        if (diff < 0) {
            diff = -diff;
        }
        total += diff;
    }
    return total;
}

long long deviation_total(const vector<int> &values, long long base) {
    long long total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        long long diff = values[i] - base;
        if (diff < 0) {
            diff = -diff;
        }
        total += diff;
    }
    return total;
}

long long peak_sample(const vector<Sample> &samples) {
    if (samples.empty()) {
        return -1;
    }
    long long best_ms = samples[0].ms;
    int best_bpm = samples[0].bpm;
    for (size_t i = 1; i < samples.size(); i += 1) {
        if (samples[i].bpm > best_bpm) {
            best_bpm = samples[i].bpm;
            best_ms = samples[i].ms;
        }
    }
    return best_ms;
}

Stats compute_stats(const Track &track) {
    Stats stats;
    vector<int> values = bpm_values(track);
    long long count = static_cast<long long>(values.size());
    stats.n = count;
    stats.base = track.base;
    if (count == 0) {
        stats.lo = 0;
        stats.hi = 0;
        stats.avg = 0;
        stats.median = 0;
        stats.spread = 0;
        stats.delta = 0;
        stats.dev = 0;
        stats.peak_ms = -1;
        return stats;
    }
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.lo = ordered[0];
    stats.hi = ordered[ordered.size() - 1];
    long long total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    stats.avg = total / count;
    stats.median = ordered[static_cast<size_t>(count / 2)];
    stats.spread = stats.hi - stats.lo;
    stats.delta = delta_total(values);
    stats.dev = deviation_total(values, track.base);
    stats.peak_ms = peak_sample(track.samples);
    return stats;
}

string format_stats(const Track &track) {
    Stats stats = compute_stats(track);
    return "STATS " + track.tid + " " + to_string(stats.n) + " " +
           to_string(stats.base) + " " + to_string(stats.lo) + " " +
           to_string(stats.hi) + " " + to_string(stats.avg) + " " +
           to_string(stats.median) + " " + to_string(stats.spread) + " " +
           to_string(stats.delta) + " " + to_string(stats.dev) + " " +
           to_string(stats.peak_ms);
}
