#include "common.hpp"

using namespace std;
using namespace engine;

const Expense* Registry::find(i64 ident) const {
    auto found = expenses_.find(ident);
    return found == expenses_.end() ? nullptr : &found->second;
}

bool Registry::contains(i64 ident) const {
    return expenses_.find(ident) != expenses_.end();
}

void Registry::put(const Expense& expense) {
    expenses_[expense.ident] = expense;
    ++revision_;
}

void Registry::drop(i64 ident) {
    if (expenses_.erase(ident) > 0) {
        ++revision_;
    }
}

bool Registry::budgetFor(const string& period, i64& out) const {
    auto found = budgets_.find(period);
    if (found == budgets_.end()) {
        return false;
    }
    out = found->second;
    return true;
}

void Registry::setBudget(const string& period, i64 limit) {
    budgets_[period] = limit;
    ++revision_;
}

void Registry::clearBudget(const string& period) {
    budgets_.erase(period);
    ++revision_;
}

vector<Expense> Registry::periodRows(const string& period) const {
    vector<Expense> rows;
    for (const auto& entry : expenses_) {
        if (entry.second.period == period) {
            rows.push_back(entry.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Expense& left, const Expense& right) {
        return left.ident < right.ident;
    });
    return rows;
}

size_t Registry::expenseCount() const {
    return expenses_.size();
}

size_t Registry::budgetCount() const {
    return budgets_.size();
}

i64 Registry::revision() const {
    return revision_;
}
