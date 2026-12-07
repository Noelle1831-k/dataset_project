#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::mastery_bp(int correct, int attempts) {
    if (attempts <= 0) return 0;
    return static_cast<i64>(correct) * 10000 / attempts;
}

Summary engine::summarize(const vector<i64>& scores) {
    Summary result;
    if (scores.empty()) return result;
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) total += value;
    size_t middle = ordered.size() / 2;
    i64 median = ordered.size() % 2 == 1 ? ordered[middle] :
                 (ordered[middle - 1] + ordered[middle]) / 2;
    result.count = static_cast<int>(ordered.size());
    result.mean = total / static_cast<i64>(ordered.size());
    result.median = median;
    result.maximum = ordered.back();
    result.minimum = ordered.front();
    return result;
}

string engine::summary_line(const vector<i64>& scores) {
    Summary stats = summarize(scores);
    return "SUMMARY count=" + to_string(stats.count) +
           " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) +
           " max=" + to_string(stats.maximum) +
           " min=" + to_string(stats.minimum);
}
