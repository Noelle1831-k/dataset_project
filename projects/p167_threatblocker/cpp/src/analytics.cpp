#include "app.hpp"

long long median_hits(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t n = values.size();
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    long long left = values[mid - 1];
    long long right = values[mid];
    return (left + right) / 2;
}

int enabled_rate_bp(int enabled, int count) {
    if (count <= 0) {
        return 0;
    }
    long long rate = static_cast<long long>(enabled) * 10000LL / count;
    return static_cast<int>(rate);
}

std::string stats_report(const Store &store) {
    std::vector<Rule> rows = store_ordered(store);
    int count = static_cast<int>(rows.size());
    if (count == 0) {
        return "STATS 0 0 0 0 0 0";
    }
    std::vector<int> values;
    long long total = 0;
    int maxsev = 0;
    int enabled = 0;
    for (int index = 0; index < count; index += 1) {
        const Rule &rule = rows[index];
        values.push_back(rule.hits);
        total += rule.hits;
        if (rule.sev > maxsev) {
            maxsev = rule.sev;
        }
        if (rule.en) {
            enabled += 1;
        }
    }
    long long mean = total / count;
    long long median = median_hits(values);
    int rate = enabled_rate_bp(enabled, count);
    return "STATS " + std::to_string(count) + " " + std::to_string(total) + " " +
           std::to_string(mean) + " " + std::to_string(median) + " " +
           std::to_string(maxsev) + " " + std::to_string(rate);
}
