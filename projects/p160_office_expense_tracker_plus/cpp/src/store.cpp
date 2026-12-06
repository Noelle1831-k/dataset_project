#include "app.hpp"

long long store_count(const Store &store) {
    return static_cast<long long>(store.expenses.size());
}

bool store_has(const Store &store, const std::string &id) {
    return store.expenses.find(id) != store.expenses.end();
}

const Expense *store_get(const Store &store, const std::string &id) {
    auto found = store.expenses.find(id);
    if (found == store.expenses.end()) {
        return nullptr;
    }
    return &found->second;
}

void store_insert(Store &store, const Expense &expense) {
    store.expenses[expense.id] = expense;
}

void store_remove(Store &store, const std::string &id) {
    store.expenses.erase(id);
}

void store_set_budget(Store &store, const std::string &category, long long limit) {
    store.budgets[category] = limit;
}

void store_drop_budget(Store &store, const std::string &category) {
    store.budgets.erase(category);
}

bool store_budget_of(const Store &store, const std::string &category, long long &limit) {
    auto found = store.budgets.find(category);
    if (found == store.budgets.end()) {
        return false;
    }
    limit = found->second;
    return true;
}

std::vector<Expense> store_category_items(const Store &store, const std::string &category) {
    std::vector<Expense> items;
    for (const auto &entry : store.expenses) {
        if (entry.second.cat == category) {
            items.push_back(entry.second);
        }
    }
    return items;
}
