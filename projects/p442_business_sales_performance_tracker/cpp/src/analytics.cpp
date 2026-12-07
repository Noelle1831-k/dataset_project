#include "app.hpp"

long long median_cents(std::vector<long long> amounts) {
    std::sort(amounts.begin(), amounts.end());
    int n = static_cast<int>(amounts.size());
    if (n == 0) {
        return 0;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return amounts[mid];
    }
    return (amounts[mid - 1] + amounts[mid]) / 2;
}

std::string top_region(const std::vector<RepAgg> &region_totals) {
    if (region_totals.empty()) {
        return "-";
    }
    std::vector<RepAgg> ordered = region_totals;
    std::sort(ordered.begin(), ordered.end(), [](const RepAgg &left, const RepAgg &right) {
        if (left.amount != right.amount) {
            return left.amount > right.amount;
        }
        return left.rep < right.rep;
    });
    return ordered[0].rep;
}

int outlier_count(const std::vector<long long> &amounts, long long mean) {
    if (mean <= 0) {
        return 0;
    }
    long long limit = mean * 2;
    int hits = 0;
    for (std::size_t i = 0; i < amounts.size(); ++i) {
        if (amounts[i] > limit) {
            hits += 1;
        }
    }
    return hits;
}

std::string run_stats(const Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 1) {
        return "ERR SYNTAX";
    }
    int month = 0;
    std::string code = check_month(tokens[1], true, month);
    if (code != "OK") {
        return code;
    }
    std::vector<const Sale *> rows = select_rows(ledger, "ALL", month, "ALL");
    int count = static_cast<int>(rows.size());
    long long total = 0;
    long long units = 0;
    std::vector<long long> amounts;
    std::vector<RepAgg> region_totals;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Sale &rec = *rows[i];
        total += rec.amount;
        units += rec.units;
        amounts.push_back(rec.amount);
        std::size_t pos = 0;
        while (pos < region_totals.size() && region_totals[pos].rep != rec.region) {
            pos += 1;
        }
        if (pos == region_totals.size()) {
            RepAgg fresh;
            fresh.rep = rec.region;
            fresh.amount = 0;
            fresh.units = 0;
            region_totals.push_back(fresh);
        }
        region_totals[pos].amount += rec.amount;
    }
    if (count == 0) {
        return "STATS count=0 total=0 units=0 mean=0 median=0 max=0 min=0 regions=0 top=- outliers=0";
    }
    long long mean = total / count;
    long long med = median_cents(amounts);
    std::sort(amounts.begin(), amounts.end());
    long long high = amounts.back();
    long long low = amounts.front();
    int outliers = outlier_count(amounts, mean);
    std::string leader = top_region(region_totals);
    std::string out = "STATS count=" + std::to_string(count);
    out += " total=" + std::to_string(total);
    out += " units=" + std::to_string(units);
    out += " mean=" + std::to_string(mean);
    out += " median=" + std::to_string(med);
    out += " max=" + std::to_string(high);
    out += " min=" + std::to_string(low);
    out += " regions=" + std::to_string(region_totals.size());
    out += " top=" + leader;
    out += " outliers=" + std::to_string(outliers);
    return out;
}
