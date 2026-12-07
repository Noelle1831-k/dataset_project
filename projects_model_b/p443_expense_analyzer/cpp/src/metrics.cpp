#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::format_report(const vector<CategoryRow> &rows) {
    vector<string> lines;
    for (const CategoryRow &row : rows) {
        lines.push_back("REPORT category=" + row.category + " spend=" +
                        to_string(row.spend) + " limit=" + to_string(row.limit) +
                        " remaining=" + to_string(row.remaining) +
                        " status=" + row.status);
    }
    return lines;
}

string engine::summary_line(const vector<CategoryRow> &rows) {
    i64 over = 0;
    i64 under = 0;
    i64 exact = 0;
    i64 unbudgeted = 0;
    i64 total_spend = 0;
    i64 total_limit = 0;
    for (const CategoryRow &row : rows) {
        total_spend += row.spend;
        if (row.limit >= 0) {
            total_limit += row.limit;
        }
        if (row.status == "OVER") {
            ++over;
        } else if (row.status == "UNDER") {
            ++under;
        } else if (row.status == "EXACT") {
            ++exact;
        } else {
            ++unbudgeted;
        }
    }
    return "SUMMARY categories=" + to_string(rows.size()) + " total_spend=" +
           to_string(total_spend) + " total_limit=" + to_string(total_limit) +
           " over=" + to_string(over) + " under=" + to_string(under) +
           " exact=" + to_string(exact) + " unbudgeted=" + to_string(unbudgeted);
}

static i64 median_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 p90_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t rank = static_cast<size_t>((90 * static_cast<i64>(values.size()) + 99) / 100) - 1;
    return values[rank];
}

string engine::stats_line(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    i64 mean = values.empty() ? 0 : total / static_cast<i64>(values.size());
    return "STATS count=" + to_string(values.size()) + " mean=" + to_string(mean) +
           " median=" + to_string(median_value(values)) +
           " p90=" + to_string(p90_value(values));
}

vector<string> engine::format_leaderboard(const vector<Expense> &selected,
                                          i64 overall_total) {
    vector<string> lines;
    i64 total = 0;
    i64 position = 1;
    for (const Expense &expense : selected) {
        total += expense.amount;
        lines.push_back("RANK pos=" + to_string(position) + " id=" + expense.ident +
                        " category=" + expense.category + " amount=" +
                        to_string(expense.amount));
        ++position;
    }
    i64 share_bp = overall_total > 0 ? (total * 10000) / overall_total : 0;
    lines.push_back("LEADERBOARD count=" + to_string(selected.size()) + " amount=" +
                    to_string(total) + " share_bp=" + to_string(share_bp));
    return lines;
}
