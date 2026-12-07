#include "common.hpp"

using namespace std;
using namespace engine;

vector<CategoryRow> engine::build_rows(const Repository &repository,
                                       const string &category) {
    vector<string> names;
    if (category.empty()) {
        names = repository.category_names();
    } else {
        names.push_back(category);
    }
    unordered_map<string, i64> spends = repository.spend_map();
    vector<CategoryRow> rows;
    for (const string &name : names) {
        i64 spend = spends.count(name) ? spends.at(name) : 0;
        rows.push_back(project_row(name, spend, repository.budget_limit(name)));
    }
    return rows;
}

vector<Expense> engine::collect_leaderboard(const Repository &repository, int width,
                                            const string &category) {
    vector<Expense> candidates;
    for (const Expense &expense : repository.ordered_expenses()) {
        if (category.empty() || expense.category == category) {
            candidates.push_back(expense);
        }
    }
    sort(candidates.begin(), candidates.end(),
         [](const Expense &left, const Expense &right) {
             if (left.amount != right.amount) {
                 return left.amount > right.amount;
             }
             return left.ident < right.ident;
         });
    if (static_cast<int>(candidates.size()) > width) {
        candidates.resize(static_cast<size_t>(width));
    }
    return candidates;
}

vector<i64> engine::derive_amounts(const Repository &repository,
                                   const string &category) {
    vector<i64> values;
    for (const Expense &expense : repository.ordered_expenses()) {
        if (category.empty() || expense.category == category) {
            values.push_back(expense.amount);
        }
    }
    sort(values.begin(), values.end());
    return values;
}
