#include "app.hpp"

using namespace std;

vector<Item> allItems(const Store &st) {
    return sortedItems(st);
}

vector<Item> filterByCategory(const Store &st, const string &cat) {
    vector<Item> out;
    vector<Item> items = allItems(st);
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].category == cat) {
            out.push_back(items[i]);
        }
    }
    return out;
}

long long totalAmount(const Store &st) {
    long long total = 0;
    for (map<int, Item>::const_iterator it = st.items.begin(); it != st.items.end(); ++it) {
        total += it->second.amount;
    }
    return total;
}

vector<Row> categoryRows(const Store &st) {
    vector<Row> rows;
    map<string, long long> totals = categoryTotals(st);
    for (map<string, long long>::const_iterator it = totals.begin(); it != totals.end(); ++it) {
        Row row;
        row.name = it->first;
        row.spend = it->second;
        row.budget = getBudget(st, it->first);
        row.delta = row.budget - row.spend;
        rows.push_back(row);
    }
    for (map<string, long long>::const_iterator it = st.budgets.begin(); it != st.budgets.end(); ++it) {
        if (totals.find(it->first) != totals.end()) {
            continue;
        }
        Row row;
        row.name = it->first;
        row.spend = 0;
        row.budget = it->second;
        row.delta = it->second;
        rows.push_back(row);
    }
    return rows;
}

int countOverBudget(const Store &st) {
    int over = 0;
    map<string, long long> totals = categoryTotals(st);
    for (map<string, long long>::const_iterator it = totals.begin(); it != totals.end(); ++it) {
        if (it->second > getBudget(st, it->first)) {
            over++;
        }
    }
    return over;
}
