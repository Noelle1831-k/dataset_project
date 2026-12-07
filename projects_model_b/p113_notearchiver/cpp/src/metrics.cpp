#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::median_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> data = values;
    sort(data.begin(), data.end());
    const size_t size = data.size();
    if (size % 2 == 1) {
        return data[size / 2];
    }
    return (data[size / 2 - 1] + data[size / 2]) / 2;
}

i64 engine::percentile_of(const vector<i64> &values, int pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> data = values;
    sort(data.begin(), data.end());
    const size_t index = (data.size() - 1) * static_cast<size_t>(pct) / 100;
    return data[index];
}

Stats engine::summarize(const vector<Note> &notes) {
    vector<i64> words;
    for (size_t i = 0; i < notes.size(); ++i) {
        words.push_back(notes[i].words);
    }
    Stats stats;
    stats.count = static_cast<int>(words.size());
    stats.mean = mean_of(words);
    stats.median = median_of(words);
    stats.p90 = percentile_of(words, 90);
    return stats;
}

string engine::header(const string &label, const vector<pair<string, i64>> &pairs) {
    string line = label;
    for (size_t i = 0; i < pairs.size(); ++i) {
        line += " " + pairs[i].first + "=" + to_string(pairs[i].second);
    }
    return line;
}
