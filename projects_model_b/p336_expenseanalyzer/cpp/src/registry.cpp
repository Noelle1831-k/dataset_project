#include "common.hpp"

using namespace std;
using namespace engine;

int Registry::size() const {
    return static_cast<int>(items.size());
}

bool Registry::contains(const string &recordId) const {
    return items.find(recordId) != items.end();
}

bool Registry::insert(const Expense &expense) {
    if (contains(expense.recordId)) {
        return false;
    }
    items.emplace(expense.recordId, expense);
    return true;
}

void Registry::put(const Expense &expense) {
    items[expense.recordId] = expense;
}

const Expense *Registry::get(const string &recordId) const {
    auto found = items.find(recordId);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::remove(const string &recordId) {
    return items.erase(recordId) > 0;
}

vector<Expense> Registry::records() const {
    vector<Expense> rows;
    rows.reserve(items.size());
    for (const auto &entry : items) {
        rows.push_back(entry.second);
    }
    return rows;
}

unordered_map<string, Expense> Registry::snapshot() const {
    return items;
}

void Registry::restore(const unordered_map<string, Expense> &saved) {
    items = saved;
}

unordered_map<string, pair<i64, int>> Registry::categoryTotals() const {
    unordered_map<string, pair<i64, int>> totals;
    for (const auto &entry : items) {
        auto &cell = totals[entry.second.category];
        cell.first += entry.second.amount;
        cell.second += 1;
    }
    return totals;
}
