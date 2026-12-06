#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

long long computeMedian(vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Summary summarize(const LedgerStore &store) {
    Summary result{0, 0, 0, 0, 0, 0};
    vector<long long> expenseValues;
    for (const Tx &item : store.items) {
        result.count += 1;
        if (item.type == 'I') {
            result.income += item.amount;
        } else {
            result.expense += item.amount;
            expenseValues.push_back(item.amount);
        }
    }
    result.net = result.income - result.expense;
    if (!expenseValues.empty()) {
        result.avgExpense = result.expense / static_cast<long long>(expenseValues.size());
    }
    result.medianExpense = computeMedian(expenseValues);
    return result;
}

string formatSummary(const Summary &summary) {
    ostringstream out;
    out << "STATS income=" << summary.income;
    out << " expense=" << summary.expense;
    out << " net=" << summary.net;
    out << " count=" << summary.count;
    out << " avg_expense=" << summary.avgExpense;
    out << " median_expense=" << summary.medianExpense;
    return out.str();
}
