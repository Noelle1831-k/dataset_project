#include "common.hpp"

namespace engine {

using namespace std;

i64 median_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return idiv(ordered[mid - 1] + ordered[mid], 2);
}

i64 percentile_nearest(const vector<i64> &ordered, i64 percent) {
    if (ordered.empty()) {
        return 0;
    }
    i64 size = static_cast<i64>(ordered.size());
    i64 index = idiv(percent * size + 99, 100) - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= size) {
        index = size - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

Outcome summarise(Registry &registry) {
    Outcome result;
    if (registry.empty()) {
        result.err = "EMPTY";
        return result;
    }
    vector<Preset> all = registry.sorted_presets();
    vector<i64> scores;
    for (size_t index = 0; index < all.size(); ++index) {
        scores.push_back(score_of(all[index]));
    }
    sort(scores.begin(), scores.end());
    i64 total = 0;
    for (size_t index = 0; index < scores.size(); ++index) {
        total += scores[index];
    }
    i64 count = static_cast<i64>(scores.size());
    i64 mean = idiv(total, count);
    i64 median = median_of(scores);
    i64 p95 = percentile_nearest(scores, 95);
    ostringstream line;
    line << "STATS count=" << count << " mean=" << mean << " median=" << median << " p95=" << p95
         << " min=" << scores.front() << " max=" << scores.back();
    result.lines.push_back(line.str());
    return result;
}

string format_match(const Preset &preset) {
    ostringstream line;
    line << "MATCH id=" << preset.id << " score=" << score_of(preset);
    return line.str();
}

string format_error(const string &code) {
    return "ERR " + code;
}

}  // namespace engine
