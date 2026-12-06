#include "app.hpp"

CategoryReport category_report(const Store &store, const std::string &category) {
    std::vector<Expense> items = category_expenses(store, category);
    CategoryReport report{};
    if (items.empty()) {
        return report;
    }
    long long total = 0;
    long long high = items[0].amount;
    long long low = items[0].amount;
    for (const Expense &item : items) {
        total += item.amount;
        if (item.amount > high) {
            high = item.amount;
        }
        if (item.amount < low) {
            low = item.amount;
        }
    }
    report.count = static_cast<long long>(items.size());
    report.total = total;
    report.mean = total / report.count;
    report.max_amount = high;
    report.min_amount = low;
    long long limit = 0;
    if (store_budget_of(store, category, limit) && total > limit) {
        report.over = 1;
    }
    return report;
}

std::string format_report(const std::string &category, const CategoryReport &report) {
    std::string line = "REPORT " + category;
    line += " count=" + std::to_string(report.count);
    line += " total=" + std::to_string(report.total);
    line += " mean=" + std::to_string(report.mean);
    line += " max=" + std::to_string(report.max_amount);
    line += " min=" + std::to_string(report.min_amount);
    line += " over=" + std::to_string(report.over);
    return line;
}

std::string overall_stats(const Store &store) {
    if (store.expenses.empty()) {
        return "STATS count=0 total=0 mean=0 median=0 cats=0 topcat=- topcat_total=0";
    }
    long long total = 0;
    long long count = store_count(store);
    std::vector<long long> amounts;
    std::unordered_map<std::string, long long> totals;
    for (const auto &entry : store.expenses) {
        const Expense &item = entry.second;
        total += item.amount;
        amounts.push_back(item.amount);
        if (totals.find(item.cat) == totals.end()) {
            totals[item.cat] = item.amount;
        } else {
            totals[item.cat] += item.amount;
        }
    }
    std::sort(amounts.begin(), amounts.end());
    long long median = amounts[static_cast<size_t>((count - 1) / 2)];
    long long mean = total / count;
    std::string best_cat = "-";
    long long best_total = -1;
    std::vector<std::string> names;
    for (const auto &entry : totals) {
        names.push_back(entry.first);
    }
    std::sort(names.begin(), names.end());
    for (const std::string &name : names) {
        long long cat_total = totals[name];
        if (cat_total > best_total) {
            best_total = cat_total;
            best_cat = name;
        }
    }
    std::string line = "STATS count=" + std::to_string(count);
    line += " total=" + std::to_string(total);
    line += " mean=" + std::to_string(mean);
    line += " median=" + std::to_string(median);
    line += " cats=" + std::to_string(static_cast<long long>(totals.size()));
    line += " topcat=" + best_cat;
    line += " topcat_total=" + std::to_string(best_total);
    return line;
}
