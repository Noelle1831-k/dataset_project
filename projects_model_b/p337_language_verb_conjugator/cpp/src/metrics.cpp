#include "common.hpp"

namespace engine {
using namespace std;

MetricsCalculator::MetricsCalculator(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Result MetricsCalculator::report() {
    vector<Verb> records = registry_.records_list();
    vector<i64> scores;
    scores.reserve(records.size());
    for (const Verb &verb : records) scores.push_back(verb.score);
    sort(scores.begin(), scores.end());
    size_t count = scores.size();
    i64 total = 0;
    for (i64 score : scores) total += score;
    i64 mean = count ? total / static_cast<i64>(count) : 0;
    i64 median = count ? scores[(count - 1) / 2] : 0;
    i64 p90 = count ? scores[((count - 1) * 90) / 100] : 0;
    int irregular = 0;
    int drills = 0;
    for (const Verb &verb : records) {
        if (verb.irregular == 1) irregular += 1;
        drills += verb.drills;
    }
    string line = "OK REPORT count=" + to_string(count) + " avg=" + to_string(mean) +
                  " median=" + to_string(median) + " p90=" + to_string(p90) +
                  " irregular=" + to_string(irregular) + " drills=" + to_string(drills);
    (void)journal_;
    return {true, {line}};
}
}
