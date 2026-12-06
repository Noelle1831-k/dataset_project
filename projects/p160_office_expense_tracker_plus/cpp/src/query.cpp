#include "app.hpp"

static bool matches_day(const Expense &expense, int low, int high) {
    return expense.day >= low && expense.day <= high;
}

std::vector<Expense> range_scan(const Store &store, int low, int high) {
    std::vector<Expense> matches;
    for (const auto &entry : store.expenses) {
        if (matches_day(entry.second, low, high)) {
            matches.push_back(entry.second);
        }
    }
    std::sort(matches.begin(), matches.end(), [](const Expense &left, const Expense &right) {
        if (left.day != right.day) {
            return left.day < right.day;
        }
        return left.id < right.id;
    });
    return matches;
}

long long count_in_range(const Store &store, int low, int high) {
    long long total = 0;
    for (const auto &entry : store.expenses) {
        if (matches_day(entry.second, low, high)) {
            total += 1;
        }
    }
    return total;
}

std::vector<Expense> category_expenses(const Store &store, const std::string &category) {
    std::vector<Expense> matches = store_category_items(store, category);
    std::sort(matches.begin(), matches.end(), [](const Expense &left, const Expense &right) {
        return left.id < right.id;
    });
    return matches;
}

std::vector<std::string> ids_in_order(const Store &store) {
    std::vector<std::string> ids;
    for (const auto &entry : store.expenses) {
        ids.push_back(entry.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}
