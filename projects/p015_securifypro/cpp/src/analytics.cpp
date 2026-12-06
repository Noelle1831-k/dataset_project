#include "app.hpp"

#include <algorithm>

std::map<std::string, int> source_occurrences(const std::vector<Record> &records) {
    std::map<std::string, int> counts;
    for (const Record &record : records) {
        counts[record.source] += 1;
    }
    return counts;
}

int median_severity(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Stats build_stats(const std::vector<Record> &records, int undo_depth) {
    Stats stats;
    std::vector<int> severities;
    for (const std::string &name : category_order()) {
        stats.categories[name] = 0;
    }
    for (const Record &record : records) {
        int severity = record.severity;
        stats.total += severity;
        severities.push_back(severity);
        stats.categories[record.category] += 1;
        if (severities.size() == 1 || severity > stats.maximum) {
            stats.maximum = severity;
        }
        if (severities.size() == 1 || severity < stats.minimum) {
            stats.minimum = severity;
        }
    }
    stats.count = static_cast<int>(severities.size());
    if (stats.count > 0) {
        stats.mean = stats.total * 100 / stats.count;
    }
    stats.median = median_severity(severities);
    stats.undo = undo_depth;
    return stats;
}

std::vector<std::string> category_report(const Stats &stats) {
    std::vector<std::string> lines;
    for (const std::string &name : category_order()) {
        int value = 0;
        std::map<std::string, int>::const_iterator found = stats.categories.find(name);
        if (found != stats.categories.end()) {
            value = found->second;
        }
        lines.push_back("CAT " + name + " " + std::to_string(value));
    }
    return lines;
}
