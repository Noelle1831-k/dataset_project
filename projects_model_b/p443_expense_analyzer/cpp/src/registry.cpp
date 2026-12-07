#include "common.hpp"

using namespace std;
using namespace engine;

bool Repository::has_expense(const string &ident) const {
    return expenses_.find(ident) != expenses_.end();
}

void Repository::add_expense(const Expense &expense) {
    if (has_expense(expense.ident)) {
        throw ProtocolError("EXISTS");
    }
    expenses_.emplace(expense.ident, expense);
}

void Repository::replace_expense(const Expense &expense) {
    expenses_[expense.ident] = expense;
}

void Repository::delete_expense(const string &ident) {
    expenses_.erase(ident);
}

const Expense *Repository::get_expense(const string &ident) const {
    auto found = expenses_.find(ident);
    return found == expenses_.end() ? nullptr : &found->second;
}

void Repository::set_budget(const string &category, i64 limit) {
    budgets_[category] = limit;
}

void Repository::clear_budget(const string &category) {
    budgets_.erase(category);
}

i64 Repository::budget_limit(const string &category) const {
    auto found = budgets_.find(category);
    return found == budgets_.end() ? -1 : found->second;
}

int Repository::count() const {
    return static_cast<int>(expenses_.size());
}

i64 Repository::total_spend() const {
    i64 total = 0;
    for (const auto &item : expenses_) {
        total += item.second.amount;
    }
    return total;
}

i64 Repository::spend_for(const string &category) const {
    i64 total = 0;
    for (const auto &item : expenses_) {
        if (item.second.category == category) {
            total += item.second.amount;
        }
    }
    return total;
}

vector<Expense> Repository::ordered_expenses() const {
    vector<Expense> result;
    result.reserve(expenses_.size());
    for (const auto &item : expenses_) {
        result.push_back(item.second);
    }
    sort(result.begin(), result.end(), [](const Expense &left, const Expense &right) {
        return left.ident < right.ident;
    });
    return result;
}

vector<string> Repository::category_names() const {
    vector<string> names;
    for (const auto &item : budgets_) {
        names.push_back(item.first);
    }
    for (const auto &item : expenses_) {
        names.push_back(item.second.category);
    }
    sort(names.begin(), names.end());
    names.erase(unique(names.begin(), names.end()), names.end());
    return names;
}

unordered_map<string, i64> Repository::spend_map() const {
    unordered_map<string, i64> totals;
    for (const auto &item : expenses_) {
        totals[item.second.category] += item.second.amount;
    }
    return totals;
}

i64 Repository::budget_total() const {
    i64 total = 0;
    for (const auto &item : budgets_) {
        total += item.second;
    }
    return total;
}
