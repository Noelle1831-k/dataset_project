#include "app.hpp"

#include <algorithm>
#include <map>

using namespace std;

string summary_line(const Store &store, int low, int high) {
    vector<Entry> entries = scan(store, low, high, "");
    long long income = 0;
    long long expense = 0;
    int expenseCount = 0;
    vector<long long> expenseValues;
    map<string, long long> categoryTotals;
    for (const Entry &entry : entries) {
        if (entry.kind == "INCOME") {
            income += entry.amount;
        } else {
            expense += entry.amount;
            expenseCount += 1;
            expenseValues.push_back(static_cast<long long>(entry.amount));
            categoryTotals[entry.category] += entry.amount;
        }
    }
    long long net = income - expense;
    long long average = 0;
    if (expenseCount > 0) {
        average = expense / expenseCount;
    }
    long long median = 0;
    if (expenseCount > 0) {
        sort(expenseValues.begin(), expenseValues.end());
        int middle = expenseCount / 2;
        if (expenseCount % 2 == 1) {
            median = expenseValues[static_cast<size_t>(middle)];
        } else {
            median = (expenseValues[static_cast<size_t>(middle - 1)] + expenseValues[static_cast<size_t>(middle)]) / 2;
        }
    }
    string topCategory = "NONE";
    long long bestTotal = -1;
    for (const pair<const string, long long> &item : categoryTotals) {
        if (item.second > bestTotal || (item.second == bestTotal && item.first < topCategory)) {
            bestTotal = item.second;
            topCategory = item.first;
        }
    }
    return "SUMMARY income=" + to_string(income) + " expense=" + to_string(expense) +
        " net=" + to_string(net) + " count=" + to_string(entries.size()) +
        " avg_expense=" + to_string(average) + " median_expense=" + to_string(median) +
        " top_category=" + topCategory;
}
