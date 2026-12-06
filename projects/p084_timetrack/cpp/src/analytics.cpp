#include "app.hpp"

Stats compute_stats(const Store &store) {
    Stats stats;
    std::vector<Entry> entries = store.entries_by_id();
    if (entries.empty()) {
        stats.count = 0;
        stats.total = 0;
        stats.avg = 0;
        stats.max_value = 0;
        stats.min_value = 0;
        stats.median = 0;
        stats.cats = 0;
        return stats;
    }
    int total = 0;
    int maximum = entries[0].minutes;
    int minimum = entries[0].minutes;
    for (std::size_t index = 0; index < entries.size(); ++index) {
        int value = entries[index].minutes;
        total += value;
        if (value > maximum) {
            maximum = value;
        }
        if (value < minimum) {
            minimum = value;
        }
    }
    std::vector<int> ordered;
    for (std::size_t index = 0; index < entries.size(); ++index) {
        ordered.push_back(entries[index].minutes);
    }
    std::sort(ordered.begin(), ordered.end());
    int count = static_cast<int>(entries.size());
    int median = ordered[static_cast<std::size_t>((count - 1) / 2)];
    stats.count = count;
    stats.total = total;
    stats.avg = total / count;
    stats.max_value = maximum;
    stats.min_value = minimum;
    stats.median = median;
    stats.cats = static_cast<int>(store.categories().size());
    return stats;
}

std::string format_stats(const Stats &stats) {
    std::ostringstream stream;
    stream << "STATS count=" << stats.count
           << " total=" << stats.total
           << " avg=" << stats.avg
           << " max=" << stats.max_value
           << " min=" << stats.min_value
           << " median=" << stats.median
           << " cats=" << stats.cats;
    return stream.str();
}

bool category_summary(const Store &store, const std::string &category,
                      CategorySummary &summary) {
    int count = 0;
    int total = 0;
    std::vector<Entry> entries = store.entries_by_id();
    for (std::size_t index = 0; index < entries.size(); ++index) {
        if (entries[index].category != category) {
            continue;
        }
        count += 1;
        total += entries[index].minutes;
    }
    if (count == 0) {
        return false;
    }
    int grand = store.total_minutes();
    int share = 0;
    if (grand > 0) {
        share = total * 10000 / grand;
    }
    summary.category = category;
    summary.count = count;
    summary.total = total;
    summary.avg = total / count;
    summary.share = share;
    return true;
}

std::string format_category(const CategorySummary &summary) {
    std::ostringstream stream;
    stream << "CAT " << summary.category
           << " count=" << summary.count
           << " total=" << summary.total
           << " avg=" << summary.avg
           << " share=" << summary.share;
    return stream.str();
}
