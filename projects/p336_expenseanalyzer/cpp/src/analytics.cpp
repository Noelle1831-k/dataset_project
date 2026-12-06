#include "app.hpp"

int totalOfKind(const Store &store, const string &kind) {
    int total = 0;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        if (store.entries[i].kind == kind) {
            total += store.entries[i].amount;
        }
    }
    return total;
}

vector<int> expenseAmounts(const Store &store) {
    vector<int> values;
    for (size_t i = 0; i < store.entries.size(); i += 1) {
        if (store.entries[i].kind == "exp") {
            values.push_back(store.entries[i].amount);
        }
    }
    sort(values.begin(), values.end());
    return values;
}

int meanExpense(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return (int)(total / (long long)values.size());
}

int medianExpense(const vector<int> &values) {
    int n = (int)values.size();
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[(size_t)(n / 2)];
    }
    return values[(size_t)(n / 2 - 1)];
}

string budgetStatus(int expense, int limit) {
    if (limit == 0) {
        return "unset";
    }
    if (expense > limit) {
        return "over";
    }
    return "ok";
}

vector<string> statsLines(const Store &store, const pair<string, int> &best) {
    int income = totalOfKind(store, "inc");
    int expense = totalOfKind(store, "exp");
    vector<int> values = expenseAmounts(store);
    vector<string> lines;
    lines.push_back("S income " + to_string(income));
    lines.push_back("S expense " + to_string(expense));
    lines.push_back("S net " + to_string(income - expense));
    lines.push_back("S count " + to_string((int)store.entries.size()));
    lines.push_back("S avg " + to_string(meanExpense(values)));
    lines.push_back("S median " + to_string(medianExpense(values)));
    lines.push_back("S limit " + to_string(store.limit));
    lines.push_back("S status " + budgetStatus(expense, store.limit));
    lines.push_back("S topcat " + best.first + " " + to_string(best.second));
    return lines;
}

string balanceLine(const Store &store) {
    int income = totalOfKind(store, "inc");
    int expense = totalOfKind(store, "exp");
    int net = income - expense;
    int remaining = 0;
    if (store.limit != 0) {
        remaining = store.limit - expense;
    }
    return "BAL " + to_string(net) + " " + to_string(store.limit) + " " + to_string(remaining) + " " + budgetStatus(expense, store.limit);
}
