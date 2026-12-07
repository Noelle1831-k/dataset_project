#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::metMedianValue(const vector<i64>& values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::metNearestRank(const vector<i64>& values, i64 tenths) {
    if (values.empty()) {
        return 0;
    }
    i64 count = static_cast<i64>(values.size());
    i64 rank = (tenths * count + 9) / 10;
    return values[static_cast<size_t>(rank - 1)];
}

vector<string> engine::metReport(const Registry& registry, const string& period) {
    vector<Expense> rows = registry.periodRows(period);
    vector<i64> values;
    i64 total = 0;
    i64 essential = 0;
    for (const Expense& row : rows) {
        values.push_back(row.amount);
        total += row.amount;
        if (row.essential == 1) {
            essential += row.amount;
        }
    }
    sort(values.begin(), values.end());
    i64 limit = 0;
    bool hasLimit = registry.budgetFor(period, limit);
    vector<string> lines;
    lines.push_back("REPORT " + period);
    lines.push_back("TOTAL " + to_string(total));
    lines.push_back("COUNT " + to_string(rows.size()));
    lines.push_back("ESSENTIAL " + to_string(essential));
    lines.push_back(hasLimit ? "BUDGET " + to_string(limit) : "BUDGET NONE");
    i64 utilization = 0;
    lines.push_back(domUtilizationBps(total, hasLimit, limit, utilization)
                        ? "UTIL_BPS " + to_string(utilization)
                        : "UTIL_BPS NONE");
    lines.push_back(hasLimit ? "VARIANCE " + to_string(limit - total) : "VARIANCE NONE");
    lines.push_back("STATUS " + domBudgetStatus(total, hasLimit, limit));
    lines.push_back("MEDIAN " + to_string(metMedianValue(values)));
    lines.push_back("P90 " + to_string(metNearestRank(values, 9)));
    i64 overage = hasLimit ? max<i64>(0, total - limit) : 0;
    lines.push_back("OVERAGE " + to_string(overage));
    map<string, pair<i64, i64>> totals;
    for (const Expense& row : rows) {
        auto& aggregate = totals[row.category];
        aggregate.first += row.amount;
        aggregate.second += 1;
    }
    string top;
    i64 topAmount = 0;
    bool hasTop = false;
    for (const auto& entry : totals) {
        if (!hasTop || entry.second.first > topAmount) {
            top = entry.first;
            topAmount = entry.second.first;
            hasTop = true;
        }
    }
    lines.push_back(hasTop ? "TOP " + top + " " + to_string(topAmount) : "TOP NONE");
    for (const auto& entry : totals) {
        lines.push_back("CAT " + entry.first + " " + to_string(entry.second.first) + " " +
                        to_string(entry.second.second));
    }
    return lines;
}
