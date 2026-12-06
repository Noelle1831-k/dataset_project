#include "app.hpp"

namespace ep {

bool storeContains(const Store &store, int id) {
    return store.expenses.find(id) != store.expenses.end();
}

Expense *storeFind(Store &store, int id) {
    auto position = store.expenses.find(id);
    if (position == store.expenses.end()) {
        return nullptr;
    }
    return &position->second;
}

void storeAdd(Store &store, const Expense &expense) {
    store.expenses[expense.id] = expense;
}

bool storeRemove(Store &store, int id) {
    return store.expenses.erase(id) > 0;
}

void storeReplace(Store &store, const Expense &expense) {
    store.expenses[expense.id] = expense;
}

std::vector<Expense> storeAll(const Store &store) {
    std::vector<Expense> result;
    for (const auto &entry : store.expenses) {
        result.push_back(entry.second);
    }
    return result;
}

void storeSetBudget(Store &store, const std::string &category, long long limit) {
    store.budgets[category] = limit;
}

bool storeHasBudget(const Store &store, const std::string &category) {
    return store.budgets.find(category) != store.budgets.end();
}

long long storeGetBudget(const Store &store, const std::string &category) {
    auto position = store.budgets.find(category);
    if (position == store.budgets.end()) {
        return -1;
    }
    return position->second;
}

void storeRemoveBudget(Store &store, const std::string &category) {
    store.budgets.erase(category);
}

}  // namespace ep
