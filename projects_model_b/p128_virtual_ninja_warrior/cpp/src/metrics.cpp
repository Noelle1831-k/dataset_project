#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

i64 percentile90(const vector<i64>& sorted_scores) {
    if (sorted_scores.empty()) {
        return 0;
    }
    i64 count = static_cast<i64>(sorted_scores.size());
    i64 index = (9 * count + 9) / 10 - 1;
    index = max<i64>(0, min<i64>(index, count - 1));
    return sorted_scores[static_cast<size_t>(index)];
}

string summarize(const Registry& registry) {
    vector<Ninja> ninjas = registry.all();
    i64 count = static_cast<i64>(ninjas.size());
    pair<i64, i64> status_counts = registry.counts();
    i64 active = status_counts.first;
    i64 down = status_counts.second;
    i64 total_score = 0;
    i64 total_missions = 0;
    vector<i64> scores;
    scores.reserve(ninjas.size());
    for (const Ninja& ninja : ninjas) {
        total_score += ninja.score;
        total_missions += ninja.missions;
        scores.push_back(ninja.score);
    }
    if (count == 0) {
        return "OK REPORT count=0 active=0 down=0 total_score=0 avg_score=0 "
               "median_score=0 p90=0 max_score=0 total_missions=0 outliers=0";
    }
    sort(scores.begin(), scores.end());
    i64 average = total_score / count;
    i64 median = scores[static_cast<size_t>((count - 1) / 2)];
    i64 p90 = percentile90(scores);
    i64 maximum = scores.back();
    i64 outliers = 0;
    if (average > 0) {
        for (i64 score : scores) {
            if (score > average * 2) {
                ++outliers;
            }
        }
    }
    return "OK REPORT count=" + to_string(count) + " active=" + to_string(active) +
           " down=" + to_string(down) + " total_score=" + to_string(total_score) +
           " avg_score=" + to_string(average) + " median_score=" +
           to_string(median) + " p90=" + to_string(p90) + " max_score=" +
           to_string(maximum) + " total_missions=" + to_string(total_missions) +
           " outliers=" + to_string(outliers);
}

}  // namespace engine
