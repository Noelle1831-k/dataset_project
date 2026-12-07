#include "common.hpp"

using namespace std;
using namespace engine;

Operations::Operations(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

string Operations::setBudget(const string& period, i64 limit) {
    i64 previous = 0;
    bool hadValue = registry_.budgetFor(period, previous);
    journal_.recordBudget(period, hadValue, previous);
    registry_.setBudget(period, limit);
    return "OK BUDGET " + period + " " + to_string(limit);
}

string Operations::add(const Expense& expense) {
    if (!domInvariantsHold(expense)) {
        return "ERR RANGE invariant";
    }
    if (registry_.contains(expense.ident)) {
        return "ERR DUPLICATE " + to_string(expense.ident);
    }
    journal_.recordAdd(expense);
    registry_.put(expense);
    return "OK ADD " + to_string(expense.ident);
}

string Operations::update(i64 ident, i64 amount, i64 day, const string& category,
                          i64 essential) {
    const Expense* old = registry_.find(ident);
    if (old == nullptr) {
        return "ERR NOTFOUND " + to_string(ident);
    }
    Expense candidate = domMakeExpense(ident, old->period, category, amount, day, essential);
    if (!domInvariantsHold(candidate)) {
        return "ERR RANGE invariant";
    }
    journal_.recordUpdate(*old);
    registry_.put(candidate);
    return "OK UPDATE " + to_string(ident);
}

string Operations::remove(i64 ident) {
    const Expense* old = registry_.find(ident);
    if (old == nullptr) {
        return "ERR NOTFOUND " + to_string(ident);
    }
    journal_.recordRemove(*old);
    registry_.drop(ident);
    return "OK REMOVE " + to_string(ident);
}
