#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Registry::add(const Expense &expense) {
    expenses[expense.ident] = expense;
}

Expense *Registry::find(const string &ident) {
    auto it = expenses.find(ident);
    return it == expenses.end() ? nullptr : &it->second;
}

const Expense *Registry::find(const string &ident) const {
    auto it = expenses.find(ident);
    return it == expenses.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &ident, Expense &removed) {
    auto it = expenses.find(ident);
    if (it == expenses.end()) {
        return false;
    }
    removed = it->second;
    expenses.erase(it);
    return true;
}

void Registry::restore(const Expense &expense) {
    expenses[expense.ident] = expense;
}

Expense *Registry::update(const string &ident, i64 amount, int day) {
    Expense *expense = find(ident);
    if (expense == nullptr) {
        return nullptr;
    }
    expense->amount = amount;
    expense->day = day;
    return expense;
}

void Registry::set_budget(const string &category, i64 limit_cents) {
    budgets[category] = limit_cents;
}

void Registry::drop_budget(const string &category) {
    budgets.erase(category);
}

bool Registry::budget(const string &category, i64 &limit_cents) const {
    auto it = budgets.find(category);
    if (it == budgets.end()) {
        return false;
    }
    limit_cents = it->second;
    return true;
}

vector<string> Registry::names() const {
    set<string> union_names;
    for (const auto &item : budgets) {
        union_names.insert(item.first);
    }
    for (const auto &item : expenses) {
        union_names.insert(item.second.category);
    }
    return vector<string>(union_names.begin(), union_names.end());
}

i64 Registry::category_total(const string &category) const {
    i64 total = 0;
    for (const auto &item : expenses) {
        if (item.second.category == category) {
            total += item.second.amount;
        }
    }
    return total;
}

int Registry::category_count(const string &category) const {
    int count = 0;
    for (const auto &item : expenses) {
        if (item.second.category == category) {
            count += 1;
        }
    }
    return count;
}

size_t Registry::size() const {
    return expenses.size();
}

}  // namespace engine
