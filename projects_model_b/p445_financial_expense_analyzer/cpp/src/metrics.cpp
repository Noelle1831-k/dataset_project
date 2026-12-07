#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> MetricsCalculator::summary() const {
    vector<string> lines;
    i64 spent_total = 0;
    i64 budget_total = 0;
    vector<string> names = registry_.names();
    for (const string &name : names) {
        BudgetAlert view = ops_alert(registry_, name);
        spent_total += view.spent;
        string budget_text = "none";
        if (view.budgeted) {
            budget_total += view.limit_cents;
            budget_text = to_string(view.limit_cents);
        }
        ostringstream row;
        row << "CATEGORY " << name << " spent=" << view.spent
            << " budget=" << budget_text << " used_bps=" << view.used_bps
            << " status=" << view.status;
        lines.push_back(row.str());
    }
    ostringstream total;
    total << "TOTAL spent=" << spent_total << " budget=" << budget_total
          << " remaining=" << (budget_total - spent_total) << " entries="
          << registry_.size() << " categories=" << names.size();
    lines.push_back(total.str());
    for (const string &name : names) {
        BudgetAlert view = ops_alert(registry_, name);
        if (view.status == "OVER") {
            lines.push_back("ALERT " + name + " over=" + to_string(view.over));
            lines.push_back("TIP " + name + " trim=" + to_string(view.over));
        }
    }
    vector<CategoryRank> ranks = search_category_ranks(registry_);
    for (size_t i = 0; i < ranks.size(); ++i) {
        lines.push_back("RANK " + to_string(i + 1) + " " + ranks[i].name + " "
                        + to_string(ranks[i].spent));
    }
    return lines;
}

vector<string> MetricsCalculator::category(const string &name) const {
    vector<Expense> selected = search_category(registry_, name);
    vector<i64> values;
    for (const Expense &expense : selected) {
        values.push_back(expense.amount);
    }
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    i64 count = static_cast<i64>(values.size());
    i64 mean = count == 0 ? 0 : total / count;
    i64 median = 0;
    if (count > 0) {
        median = values[static_cast<size_t>(count / 2)];
        if (count % 2 == 0) {
            median = (values[static_cast<size_t>(count / 2 - 1)] + median) / 2;
        }
    }
    i64 p90 = 0;
    if (count > 0) {
        i64 index = max(0LL, (9 * count + 9) / 10 - 1);
        p90 = values[static_cast<size_t>(index)];
    }
    i64 maximum = count == 0 ? 0 : values.back();
    ostringstream header;
    header << "CATEGORY " << name << " spent=" << total << " count=" << count
           << " mean=" << mean << " median=" << median << " p90=" << p90
           << " max=" << maximum;
    vector<string> lines;
    lines.push_back(header.str());
    for (const Expense &expense : selected) {
        lines.push_back("EXPENSE " + expense.ident + " " + to_string(expense.amount) + " "
                        + to_string(expense.day) + " " + expense.category);
    }
    return lines;
}

vector<string> met_render_top(const Registry &registry, i64 limit) {
    vector<Expense> selected = search_ranked(registry, limit);
    vector<string> lines;
    for (size_t i = 0; i < selected.size(); ++i) {
        const Expense &expense = selected[i];
        lines.push_back("TOP " + to_string(i + 1) + " " + expense.ident + " "
                        + to_string(expense.amount) + " " + expense.category + " "
                        + to_string(expense.day));
    }
    lines.push_back("TOPN total=" + to_string(search_total(selected)) + " count="
                    + to_string(selected.size()));
    return lines;
}

}  // namespace engine
