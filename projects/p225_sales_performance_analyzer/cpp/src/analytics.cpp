#include "app.hpp"

long long integer_mean(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / static_cast<long long>(count);
}

int lower_median(const std::vector<int> &sorted_amounts, int count) {
    if (count <= 0) {
        return 0;
    }
    int index = (count - 1) / 2;
    return sorted_amounts[static_cast<std::size_t>(index)];
}

Stats compute_stats(Store &store, bool has_region, const std::string &region) {
    Stats stats = Stats{0, 0, 0, 0, 0, 0, 0, 0};
    std::vector<int> amounts;
    std::set<std::string> reps;
    std::vector<int> ids = sorted_ids(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Record rec = require_record(store, ids[i]);
        if (has_region && rec.region != region) {
            continue;
        }
        stats.count += 1;
        stats.total += static_cast<long long>(rec.amount);
        stats.units += static_cast<long long>(rec.units);
        amounts.push_back(rec.amount);
        reps.insert(rec.rep);
        if (stats.count == 1 || rec.amount > stats.max_value) {
            stats.max_value = rec.amount;
        }
        if (stats.count == 1 || rec.amount < stats.min_value) {
            stats.min_value = rec.amount;
        }
    }
    std::sort(amounts.begin(), amounts.end());
    stats.median = lower_median(amounts, stats.count);
    stats.mean = integer_mean(stats.total, stats.count);
    stats.reps = static_cast<int>(reps.size());
    return stats;
}

std::string render_stats(const Stats &stats) {
    std::string text = "STATS " + std::to_string(stats.count);
    text += " total=" + std::to_string(stats.total);
    text += " mean=" + std::to_string(stats.mean);
    text += " median=" + std::to_string(stats.median);
    text += " max=" + std::to_string(stats.max_value);
    text += " min=" + std::to_string(stats.min_value);
    text += " units=" + std::to_string(stats.units);
    text += " reps=" + std::to_string(stats.reps);
    return text;
}

void apply_stats(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out) {
    std::size_t n = expect_range(tokens, 1, 2);
    bool has_region = false;
    std::string region;
    if (n == 2) {
        region = parse_region(tokens[1]);
        has_region = true;
    }
    Stats stats = compute_stats(store, has_region, region);
    out.push_back(render_stats(stats));
}
