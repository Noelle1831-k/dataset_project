#include "app.hpp"

#include <algorithm>
#include <map>
#include <set>

Stats analytics_compute(const Store &store) {
    Stats stats{0, 0, 0, 0, 0, "none"};
    if (store.records.empty()) {
        return stats;
    }
    int total = 0;
    int rating_total = 0;
    std::set<std::string> cultures;
    std::map<std::string, int> form_counts;
    std::vector<int> ratings;
    for (std::size_t pos = 0; pos < store.records.size(); pos += 1) {
        const Record &record = store.records[pos];
        total += record.duration;
        rating_total += record.rating;
        cultures.insert(record.culture);
        form_counts[record.form] += 1;
        ratings.push_back(record.rating);
    }
    std::sort(ratings.begin(), ratings.end());
    int count = static_cast<int>(store.records.size());
    std::string top;
    int best_count = -1;
    for (auto it = form_counts.begin(); it != form_counts.end(); ++it) {
        if (it->second > best_count) {
            best_count = it->second;
            top = it->first;
        }
    }
    stats.count = count;
    stats.total = total;
    stats.avg = rating_total / count;
    stats.median = ratings[static_cast<std::size_t>((count - 1) / 2)];
    stats.cultures = static_cast<int>(cultures.size());
    stats.top = top;
    return stats;
}

std::string analytics_line(const Store &store) {
    Stats stats = analytics_compute(store);
    if (stats.count == 0) {
        return "STATS count=0 total_duration=0 avg_rating=0 median_rating=0 cultures=0 top_form=none";
    }
    return "STATS count=" + std::to_string(stats.count) +
           " total_duration=" + std::to_string(stats.total) +
           " avg_rating=" + std::to_string(stats.avg) +
           " median_rating=" + std::to_string(stats.median) +
           " cultures=" + std::to_string(stats.cultures) +
           " top_form=" + stats.top;
}
