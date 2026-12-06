#include "app.hpp"

long long total_spend(const Store &store) {
    long long total = 0;
    for (std::map<int, Vendor>::const_iterator it = store.vendors.begin();
         it != store.vendors.end(); ++it) {
        total += it->second.spend;
    }
    return total;
}

long long total_score(const Store &store) {
    long long total = 0;
    for (std::map<int, Vendor>::const_iterator it = store.vendors.begin();
         it != store.vendors.end(); ++it) {
        total += it->second.score;
    }
    return total;
}

int median_score(const Store &store) {
    std::vector<int> scores;
    for (std::map<int, Vendor>::const_iterator it = store.vendors.begin();
         it != store.vendors.end(); ++it) {
        scores.push_back(it->second.score);
    }
    std::sort(scores.begin(), scores.end());
    if (scores.empty()) {
        return 0;
    }
    std::size_t index = (scores.size() - 1) / 2;
    return scores[index];
}

std::string format_row(const Vendor &vendor) {
    char buffer[160];
    std::snprintf(buffer, sizeof(buffer), "%d %s %s %d %lld", vendor.id,
                  vendor.name.c_str(), vendor.tier.c_str(), vendor.score,
                  vendor.spend);
    return std::string(buffer);
}

std::vector<std::string> format_rows(const std::vector<Vendor *> &rows) {
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(format_row(*rows[index]));
    }
    return lines;
}

std::vector<int> tier_totals(const Store &store) {
    std::vector<int> totals;
    totals.push_back(store_tier_count(store, "A"));
    totals.push_back(store_tier_count(store, "B"));
    totals.push_back(store_tier_count(store, "C"));
    return totals;
}

std::vector<std::string> report_lines(Store &store) {
    int count = store_count(store);
    long long spend = total_spend(store);
    long long average = 0;
    if (count > 0) {
        average = total_score(store) / count;
    }
    int median = median_score(store);
    int alerts = alert_count(store);
    std::vector<int> tiers = tier_totals(store);
    std::vector<std::string> lines;
    char report[128];
    std::snprintf(report, sizeof(report), "REPORT %d %lld %lld %d %d", count,
                  spend, average, median, alerts);
    lines.push_back(std::string(report));
    char tier_line[64];
    std::snprintf(tier_line, sizeof(tier_line), "TIERS %d %d %d", tiers[0],
                  tiers[1], tiers[2]);
    lines.push_back(std::string(tier_line));
    return lines;
}
