#include "app.hpp"

using namespace std;

vector<Sample> scan_samples(const Track &track, long long low, long long high) {
    vector<Sample> found;
    size_t pos = 0;
    while (pos < track.samples.size() && track.samples[pos].ms < low) {
        pos += 1;
    }
    while (pos < track.samples.size() && track.samples[pos].ms <= high) {
        found.push_back(track.samples[pos]);
        pos += 1;
    }
    return found;
}

string format_range(const string &tid, const vector<Sample> &pairs) {
    if (pairs.empty()) {
        return "RANGE " + tid + " 0 0 0 0 0 -1 -1";
    }
    long long total = 0;
    int low = pairs[0].bpm;
    int high = pairs[0].bpm;
    vector<int> values;
    for (size_t i = 0; i < pairs.size(); i += 1) {
        int value = pairs[i].bpm;
        values.push_back(value);
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    sort(values.begin(), values.end());
    int count = static_cast<int>(pairs.size());
    int median = values[static_cast<size_t>(count / 2)];
    long long avg = total / static_cast<long long>(count);
    return "RANGE " + tid + " " + to_string(count) + " " + to_string(avg) + " " +
           to_string(low) + " " + to_string(high) + " " + to_string(median) + " " +
           to_string(pairs[0].ms) + " " + to_string(pairs[pairs.size() - 1].ms);
}

long long total_span(const vector<Sample> &pairs) {
    if (pairs.empty()) {
        return 0;
    }
    return pairs[pairs.size() - 1].ms - pairs[0].ms;
}
