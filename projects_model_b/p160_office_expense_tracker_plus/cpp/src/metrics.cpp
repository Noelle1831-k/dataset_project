#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::expense_stats(const vector<Expense> &items) {
    Stats stats;
    vector<i64> values;
    for (const Expense &item : items) {
        values.push_back(item.amount_cents);
    }
    sort(values.begin(), values.end());
    stats.count = values.size();
    if (stats.count == 0) {
        return stats;
    }
    for (i64 value : values) {
        stats.total += value;
    }
    stats.mean = stats.total / static_cast<i64>(stats.count);
    stats.median = values[stats.count / 2];
    size_t rank = (90 * stats.count + 99) / 100;
    stats.p90 = values[rank - 1];
    return stats;
}

vector<string> engine::render_filter(const SearchResult &result) {
    i64 total = 0;
    for (const Expense &item : result.items) {
        total += item.amount_cents;
    }
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(result.items.size()) + " total_cents=" + to_string(total));
    for (const Expense &item : result.items) {
        lines.push_back("EXPENSE id=" + item.expense_id + " category=" + item.category +
                        " amount_cents=" + to_string(item.amount_cents));
    }
    return lines;
}

string engine::render_stats(const string &scope, const vector<Expense> &items, i64 limit) {
    Stats stats = expense_stats(items);
    int over = scope != "*" && limit != UNSET_BUDGET && stats.total > limit ? 1 : 0;
    return "STATS category=" + scope + " count=" + to_string(stats.count) +
           " total_cents=" + to_string(stats.total) + " mean_cents=" + to_string(stats.mean) +
           " median_cents=" + to_string(stats.median) + " p90_cents=" + to_string(stats.p90) +
           " over_budget=" + to_string(over);
}

vector<string> engine::render_top(const vector<CategoryRow> &rows) {
    vector<string> lines;
    lines.push_back("TOP k=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " category=" + rows[index].name +
                        " total_cents=" + to_string(rows[index].spend_cents) +
                        " count=" + to_string(rows[index].count));
    }
    return lines;
}

vector<string> engine::render_categories(const Registry &registry) {
    vector<CategoryRow> rows = category_rows(registry);
    vector<string> lines;
    lines.push_back("CATEGORIES count=" + to_string(rows.size()));
    for (const CategoryRow &row : rows) {
        lines.push_back("CATEGORY name=" + row.name + " spend_cents=" + to_string(row.spend_cents) +
                        " budget_cents=" + budget_label(row.budget_cents) +
                        " over_budget=" + to_string(row.over_budget));
    }
    return lines;
}
