#include "app.hpp"

#include <algorithm>

long long lowerMedian(const std::vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<long long> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::vector<Entry> collectSubset(const Store &store, const std::string &region,
                                 const std::string &kind) {
    std::vector<Entry> chosen;
    std::vector<Entry> entries = allEntries(store);
    for (size_t i = 0; i < entries.size(); i += 1) {
        if (matchesEntry(entries[i], region, kind, 0)) {
            chosen.push_back(entries[i]);
        }
    }
    return chosen;
}

Stats computeStats(const Store &store, const std::string &region,
                   const std::string &kind) {
    std::vector<Entry> chosen = collectSubset(store, region, kind);
    Stats stats;
    stats.count = static_cast<long long>(chosen.size());
    stats.total_quality = 0;
    stats.avg_quality = 0;
    stats.median_quality = 0;
    stats.max_quality = 0;
    stats.total_visits = 0;
    stats.avg_visits = 0;
    stats.median_visits = 0;
    stats.regions = 0;
    if (chosen.empty()) {
        return stats;
    }
    std::vector<long long> qualities;
    std::vector<long long> visits;
    for (size_t i = 0; i < chosen.size(); i += 1) {
        qualities.push_back(chosen[i].quality);
        visits.push_back(chosen[i].visits);
        stats.total_quality += chosen[i].quality;
        stats.total_visits += chosen[i].visits;
        if (chosen[i].quality > stats.max_quality) {
            stats.max_quality = chosen[i].quality;
        }
    }
    stats.avg_quality = stats.total_quality / stats.count;
    stats.median_quality = lowerMedian(qualities);
    stats.avg_visits = stats.total_visits / stats.count;
    stats.median_visits = lowerMedian(visits);
    stats.regions = static_cast<long long>(distinctRegions(chosen));
    return stats;
}

std::string statsLine(const Stats &stats) {
    return "STATS " + std::to_string(stats.count) + " " +
           std::to_string(stats.total_quality) + " " +
           std::to_string(stats.avg_quality) + " " +
           std::to_string(stats.median_quality) + " " +
           std::to_string(stats.max_quality) + " " +
           std::to_string(stats.total_visits) + " " +
           std::to_string(stats.avg_visits) + " " +
           std::to_string(stats.median_visits) + " " +
           std::to_string(stats.regions);
}
