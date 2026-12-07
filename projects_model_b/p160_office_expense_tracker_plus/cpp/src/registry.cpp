#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::contains(const string &expense_id) const {
    return expenses_.find(expense_id) != expenses_.end();
}

void Registry::add(const Expense &expense) {
    expenses_[expense.expense_id] = expense;
}

const Expense &Registry::require(const string &expense_id) const {
    auto found = expenses_.find(expense_id);
    if (found == expenses_.end()) {
        throw CommandError("NOT_FOUND");
    }
    return found->second;
}

void Registry::remove(const string &expense_id) {
    require(expense_id);
    expenses_.erase(expense_id);
}

void Registry::set_budget(const string &category, i64 limit_cents) {
    budgets_[category] = limit_cents;
}

i64 Registry::budget_for(const string &category) const {
    auto found = budgets_.find(category);
    return found == budgets_.end() ? UNSET_BUDGET : found->second;
}

i64 Registry::spend_for(const string &scope) const {
    i64 total = 0;
    for (const auto &entry : expenses_) {
        if (scope == "*" || entry.second.category == scope) {
            total += entry.second.amount_cents;
        }
    }
    return total;
}

size_t Registry::active_count() const {
    return expenses_.size();
}

vector<Expense> Registry::active_items() const {
    vector<Expense> items;
    for (const auto &entry : expenses_) {
        items.push_back(entry.second);
    }
    return items;
}

vector<string> Registry::category_names() const {
    set<string> names;
    for (const auto &entry : expenses_) {
        names.insert(entry.second.category);
    }
    for (const auto &entry : budgets_) {
        names.insert(entry.first);
    }
    return vector<string>(names.begin(), names.end());
}

RegistrySnapshot Registry::snapshot() const {
    RegistrySnapshot state;
    state.expenses = expenses_;
    state.budgets = budgets_;
    state.revision = revision_;
    return state;
}

void Registry::restore(const RegistrySnapshot &state) {
    expenses_ = state.expenses;
    budgets_ = state.budgets;
    revision_ = state.revision;
}

i64 Registry::revision() const {
    return revision_;
}

void Registry::bump_revision() {
    revision_ += 1;
}
