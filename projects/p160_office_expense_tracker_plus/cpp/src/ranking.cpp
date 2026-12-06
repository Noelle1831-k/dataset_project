#include "app.hpp"

static bool rank_less(const Expense &left, const Expense &right) {
    if (left.amount != right.amount) {
        return left.amount > right.amount;
    }
    return left.id < right.id;
}

std::vector<Expense> rank_all(const Store &store) {
    std::vector<Expense> items;
    for (const auto &entry : store.expenses) {
        items.push_back(entry.second);
    }
    std::sort(items.begin(), items.end(), rank_less);
    return items;
}

std::vector<Expense> top_expenses(const Store &store, long long k) {
    if (k <= 0) {
        return {};
    }
    std::vector<Expense> ranked = rank_all(store);
    long long limit = k;
    if (limit > static_cast<long long>(ranked.size())) {
        limit = static_cast<long long>(ranked.size());
    }
    std::vector<Expense> selected;
    long long index = 0;
    while (index < limit) {
        selected.push_back(ranked[static_cast<size_t>(index)]);
        index += 1;
    }
    return selected;
}

std::vector<Expense> rank_category(const Store &store, const std::string &category) {
    std::vector<Expense> items = category_expenses(store, category);
    std::sort(items.begin(), items.end(), rank_less);
    return items;
}
