#include "common.hpp"

using namespace std;
using namespace engine;

SearchResult engine::filter_items(const vector<Expense> &items, const string &scope,
                                  i64 minimum, i64 maximum) {
    SearchResult result;
    for (const Expense &item : items) {
        if ((scope == "*" || item.category == scope) &&
            item.amount_cents >= minimum && item.amount_cents <= maximum) {
            result.items.push_back(item);
        }
    }
    sort(result.items.begin(), result.items.end(), [](const Expense &left, const Expense &right) {
        if (left.amount_cents != right.amount_cents) {
            return left.amount_cents > right.amount_cents;
        }
        return left.expense_id < right.expense_id;
    });
    result.status = result.items.empty() ? Status::Empty : Status::Ok;
    return result;
}

vector<CategoryRow> engine::category_totals(const vector<Expense> &items) {
    map<string, CategoryRow> groups;
    for (const Expense &item : items) {
        CategoryRow &row = groups[item.category];
        row.name = item.category;
        row.spend_cents += item.amount_cents;
        row.count += 1;
    }
    vector<CategoryRow> rows;
    for (const auto &entry : groups) {
        rows.push_back(entry.second);
    }
    return rows;
}

vector<CategoryRow> engine::category_rows(const Registry &registry) {
    vector<CategoryRow> rows;
    for (const string &name : registry.category_names()) {
        CategoryRow row;
        row.name = name;
        row.spend_cents = registry.spend_for(name);
        row.budget_cents = registry.budget_for(name);
        row.over_budget = is_over_budget(row.spend_cents, row.budget_cents) ? 1 : 0;
        rows.push_back(row);
    }
    return rows;
}

vector<CategoryRow> engine::ranked_categories(const vector<Expense> &items, int limit) {
    vector<CategoryRow> rows = category_totals(items);
    sort(rows.begin(), rows.end(), [](const CategoryRow &left, const CategoryRow &right) {
        if (left.spend_cents != right.spend_cents) {
            return left.spend_cents > right.spend_cents;
        }
        return left.name < right.name;
    });
    if (rows.size() > static_cast<size_t>(limit)) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
