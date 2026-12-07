#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<Expense> search_category(const Registry &registry, const string &category) {
    vector<Expense> selected;
    for (const auto &item : registry.expenses) {
        if (item.second.category == category) {
            selected.push_back(item.second);
        }
    }
    sort(selected.begin(), selected.end(), [](const Expense &left, const Expense &right) {
        if (left.amount != right.amount) {
            return left.amount > right.amount;
        }
        return left.ident < right.ident;
    });
    return selected;
}

vector<Expense> search_ranked(const Registry &registry, i64 limit) {
    vector<Expense> pool;
    for (const auto &item : registry.expenses) {
        pool.push_back(item.second);
    }
    sort(pool.begin(), pool.end(), [](const Expense &left, const Expense &right) {
        if (left.amount != right.amount) {
            return left.amount > right.amount;
        }
        return left.ident < right.ident;
    });
    if (limit < static_cast<i64>(pool.size())) {
        pool.resize(static_cast<size_t>(limit));
    }
    return pool;
}

vector<CategoryRank> search_category_ranks(const Registry &registry, size_t display) {
    vector<CategoryRank> rows;
    for (const string &name : registry.names()) {
        rows.push_back(CategoryRank{name, registry.category_total(name)});
    }
    sort(rows.begin(), rows.end(), [](const CategoryRank &left, const CategoryRank &right) {
        if (left.spent != right.spent) {
            return left.spent > right.spent;
        }
        return left.name < right.name;
    });
    if (rows.size() > display) {
        rows.resize(display);
    }
    return rows;
}

i64 search_total(const vector<Expense> &expenses) {
    i64 total = 0;
    for (const Expense &expense : expenses) {
        total += expense.amount;
    }
    return total;
}

}  // namespace engine
