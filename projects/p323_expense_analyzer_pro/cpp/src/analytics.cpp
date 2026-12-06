#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <set>

long long medianAmount(const Store &store) {
    std::vector<long long> amounts;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        amounts.push_back(it->second.amount);
    }
    std::sort(amounts.begin(), amounts.end());
    std::size_t size = amounts.size();
    if (size == 0) {
        return 0;
    }
    std::size_t middle = size / 2;
    if (size % 2 == 1) {
        return amounts[middle];
    }
    return (amounts[middle - 1] + amounts[middle]) / 2;
}

std::size_t distinctDates(const Store &store) {
    std::set<long long> seen;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        seen.insert(it->second.date);
    }
    return seen.size();
}

std::string budgetStatus(const Store &store, const std::string &category, long long total) {
    if (!store.hasBudget(category)) {
        return "UNSET";
    }
    long long limit = store.budgetOf(category);
    if (total > limit) {
        return "OVER";
    }
    if (total == limit) {
        return "EXACT";
    }
    return "UNDER";
}

std::pair<std::string, long long> topCategory(const Store &store) {
    std::map<std::string, long long> totals = spendByCategory(store);
    std::string best;
    long long bestTotal = 0;
    bool found = false;
    for (std::map<std::string, long long>::const_iterator it = totals.begin();
         it != totals.end(); ++it) {
        if (!found || it->second > bestTotal) {
            best = it->first;
            bestTotal = it->second;
            found = true;
        }
    }
    if (!found) {
        return std::make_pair(std::string("-"), 0LL);
    }
    return std::make_pair(best, bestTotal);
}

long long meanAmount(const Store &store, long long grand) {
    std::size_t size = store.count();
    if (size == 0) {
        return 0;
    }
    return grand / static_cast<long long>(size);
}

std::vector<std::string> cmdReport(Store &store) {
    std::vector<std::string> lines;
    std::map<std::string, long long> totals = spendByCategory(store);
    long long grand = 0;
    for (std::map<std::string, long long>::const_iterator it = totals.begin();
         it != totals.end(); ++it) {
        grand += it->second;
    }
    std::vector<std::string> names = store.categoryNames();
    lines.push_back("REPORT " + std::to_string(names.size()) + " " + std::to_string(grand));
    for (std::size_t i = 0; i < names.size(); i += 1) {
        long long total = 0;
        std::map<std::string, long long>::const_iterator it = totals.find(names[i]);
        if (it != totals.end()) {
            total = it->second;
        }
        long long limit = store.budgetOf(names[i]);
        long long variance = limit - total;
        lines.push_back("C " + names[i] + " " + std::to_string(total) + " " +
                        std::to_string(limit) + " " + std::to_string(variance) + " " +
                        budgetStatus(store, names[i], total));
    }
    lines.push_back("MEAN " + std::to_string(store.count()) + " " +
                    std::to_string(meanAmount(store, grand)));
    lines.push_back("MEDIAN " + std::to_string(medianAmount(store)));
    std::pair<std::string, long long> best = topCategory(store);
    lines.push_back("TOP " + best.first + " " + std::to_string(best.second));
    std::size_t dates = distinctDates(store);
    long long projected = 0;
    if (dates > 0) {
        projected = grand * 30 / static_cast<long long>(dates);
    }
    lines.push_back("FORECAST " + std::to_string(projected));
    return lines;
}
