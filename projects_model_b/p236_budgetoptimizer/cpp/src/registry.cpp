#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Category &category) {
    items[category.name] = category;
}

void Registry::drop(const string &name) {
    items.erase(name);
}

void Registry::restore(const Snapshot &snapshot) {
    Category category = restoreCategory(snapshot);
    add(category);
}

Category &Registry::require(const string &name) {
    auto found = items.find(name);
    if (found == items.end()) {
        throw LexError("UNKNOWN");
    }
    return found->second;
}

bool Registry::contains(const string &name) const {
    return items.find(name) != items.end();
}

size_t Registry::count() const {
    return items.size();
}

i64 Registry::totalBudget() const {
    i64 total = 0;
    for (const auto &entry : items) {
        total += entry.second.budget;
    }
    return total;
}

i64 Registry::totalSpent() const {
    i64 total = 0;
    for (const auto &entry : items) {
        total += entry.second.spent;
    }
    return total;
}

i64 Registry::totalExpenses() const {
    i64 total = 0;
    for (const auto &entry : items) {
        total += entry.second.count;
    }
    return total;
}

i64 Registry::overCount() const {
    i64 total = 0;
    for (const auto &entry : items) {
        if (entry.second.spent > entry.second.budget) {
            total += 1;
        }
    }
    return total;
}

vector<i64> Registry::budgets() const {
    vector<i64> values;
    for (const auto &entry : items) {
        values.push_back(entry.second.budget);
    }
    sort(values.begin(), values.end());
    return values;
}
