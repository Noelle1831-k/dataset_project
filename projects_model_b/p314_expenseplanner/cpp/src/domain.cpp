#include "common.hpp"

using namespace std;
using namespace engine;

Expense engine::domMakeExpense(i64 ident, const string& period, const string& category,
                               i64 amount, i64 day, i64 essential) {
    Expense expense;
    expense.ident = ident;
    expense.period = period;
    expense.category = category;
    expense.amount = amount;
    expense.day = day;
    expense.essential = essential;
    return expense;
}

bool engine::domInvariantsHold(const Expense& expense) {
    if (expense.ident < 1 || expense.amount < 0 || expense.day < 1 || expense.day > 31) {
        return false;
    }
    if (expense.essential != 0 && expense.essential != 1) {
        return false;
    }
    for (char ch : expense.category) {
        if (ch >= 'A' && ch <= 'Z') {
            return false;
        }
    }
    return true;
}

string engine::domRowLine(const Expense& expense) {
    return "ROW " + to_string(expense.ident) + " " + expense.category + " " +
           to_string(expense.amount) + " " + to_string(expense.day) + " " +
           to_string(expense.essential);
}

string engine::domBudgetStatus(i64 total, bool hasLimit, i64 limit) {
    if (!hasLimit) {
        return "NO_BUDGET";
    }
    if (total < limit) {
        return "UNDER";
    }
    if (total == limit) {
        return "AT";
    }
    return "OVER";
}

bool engine::domUtilizationBps(i64 total, bool hasLimit, i64 limit, i64& out) {
    if (!hasLimit) {
        return false;
    }
    if (limit == 0) {
        out = total == 0 ? 0 : 10000;
    } else {
        out = total * 10000 / limit;
    }
    return true;
}
