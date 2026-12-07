#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::renderRecord(const Expense &item) {
    return {"RECORD " + item.recordId + " " + item.category + " " +
            to_string(item.amount) + " " + to_string(item.essential)};
}

Summary engine::calculate(const vector<Expense> &records, i64 budget) {
    Summary summary;
    vector<i64> amounts;
    summary.count = static_cast<i64>(records.size());
    for (const Expense &item : records) {
        summary.total += item.amount;
        amounts.push_back(item.amount);
        if (item.essential == ESSENTIAL) {
            summary.essential += 1;
        } else {
            summary.optional += 1;
        }
    }
    summary.mean = summary.count > 0 ? summary.total / summary.count : 0;
    amounts = collectAmounts(records);
    sort(amounts.begin(), amounts.end());
    if (summary.count == 0) {
        summary.median = 0;
    } else if (summary.count % 2 == 1) {
        summary.median = amounts[static_cast<size_t>(summary.count / 2)];
    } else {
        size_t right = static_cast<size_t>(summary.count / 2);
        summary.median = (amounts[right - 1] + amounts[right]) / 2;
    }
    summary.over = budget > 0 && summary.total > budget ? 1 : 0;
    summary.budget = budget;
    summary.status = budgetStatus(summary.total, budget);
    return summary;
}

vector<string> engine::renderReport(const Summary &summary) {
    return {"REPORT count=" + to_string(summary.count) +
            " total=" + to_string(summary.total) +
            " mean=" + to_string(summary.mean) +
            " median=" + to_string(summary.median) +
            " essential=" + to_string(summary.essential) +
            " optional=" + to_string(summary.optional) +
            " over=" + to_string(summary.over) +
            " budget=" + to_string(summary.budget) +
            " status=" + summary.status};
}

vector<string> engine::renderFilter(const vector<Expense> &rows) {
    vector<string> lines;
    lines.push_back("COUNT " + to_string(rows.size()));
    for (const Expense &item : rows) {
        lines.push_back("ITEM " + item.recordId + " " + item.category + " " +
                        to_string(item.amount) + " " + to_string(item.essential));
    }
    lines.push_back("END");
    return lines;
}

vector<string> engine::renderLeaderboard(const vector<CategoryRow> &rows) {
    vector<string> lines;
    lines.push_back("COUNT " + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " " + rows[index].category + " " +
                        to_string(rows[index].total) + " " + to_string(rows[index].records));
    }
    lines.push_back("END");
    return lines;
}
