#include "app.hpp"

#include <algorithm>

static int median_scores(const std::vector<int> &values) {
    int size = static_cast<int>(values.size());
    if (size == 0) {
        return 0;
    }
    int middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Stats build_stats(const Store &store) {
    std::vector<int> scores;
    int edited = 0;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        scores.push_back(score_of(it->second));
        if (it->second.edits > 0) {
            edited += 1;
        }
    }
    std::sort(scores.begin(), scores.end());
    int total = 0;
    for (std::size_t i = 0; i < scores.size(); i += 1) {
        total += scores[i];
    }
    Stats stats;
    stats.count = static_cast<int>(scores.size());
    stats.edited = edited;
    stats.sum = total;
    stats.avg = stats.count == 0 ? 0 : total / stats.count;
    stats.median = median_scores(scores);
    stats.min_score = stats.count == 0 ? 0 : scores.front();
    stats.max_score = stats.count == 0 ? 0 : scores.back();
    std::vector<Item> leaders = ranked_clips(store, 1);
    stats.top = leaders.empty() ? "-" : leaders[0].id;
    return stats;
}

std::string format_stats(const Stats &stats) {
    return "STATS count=" + std::to_string(stats.count) +
           " edited=" + std::to_string(stats.edited) +
           " sum=" + std::to_string(stats.sum) +
           " avg=" + std::to_string(stats.avg) +
           " median=" + std::to_string(stats.median) +
           " min=" + std::to_string(stats.min_score) +
           " max=" + std::to_string(stats.max_score) +
           " top=" + stats.top;
}
