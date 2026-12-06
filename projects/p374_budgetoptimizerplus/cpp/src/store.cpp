#include "app.hpp"

using namespace std;

bool State::hasExpense(int eid) const {
    return expenses.find(eid) != expenses.end();
}

Expense *State::getExpense(int eid) {
    map<int, Expense>::iterator it = expenses.find(eid);
    if (it == expenses.end()) {
        return nullptr;
    }
    return &it->second;
}

void State::addExpense(const Expense &expense) {
    expenses[expense.eid] = expense;
}

void State::dropExpense(int eid) {
    expenses.erase(eid);
}

bool State::hasGoal(int gid) const {
    return goals.find(gid) != goals.end();
}

Goal *State::getGoal(int gid) {
    map<int, Goal>::iterator it = goals.find(gid);
    if (it == goals.end()) {
        return nullptr;
    }
    return &it->second;
}

void State::addGoal(const Goal &goal) {
    goals[goal.gid] = goal;
}

void State::dropGoal(int gid) {
    goals.erase(gid);
}

long long State::categorySpend(const string &category) const {
    long long total = 0;
    for (const pair<const int, Expense> &entry : expenses) {
        if (entry.second.category == category) {
            total += entry.second.amount;
        }
    }
    return total;
}

int State::categoryCount(const string &category) const {
    int count = 0;
    for (const pair<const int, Expense> &entry : expenses) {
        if (entry.second.category == category) {
            count += 1;
        }
    }
    return count;
}

long long State::totalSpend() const {
    long long total = 0;
    for (const pair<const int, Expense> &entry : expenses) {
        total += entry.second.amount;
    }
    return total;
}

long long State::remaining() const {
    return balance - totalSpend();
}

void History::push(const UndoRecord &record) {
    records.push_back(record);
}

bool History::empty() const {
    return records.empty();
}

UndoRecord History::pop() {
    UndoRecord record = records.back();
    records.pop_back();
    return record;
}
