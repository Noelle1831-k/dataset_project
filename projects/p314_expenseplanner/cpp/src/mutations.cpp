#include "app.hpp"

namespace ep {

static Expense makeExpense(const Command &command) {
    Expense expense;
    expense.id = command.id;
    expense.category = command.category;
    expense.amount = command.amount;
    expense.day = command.day;
    return expense;
}

std::string addExpense(Store &store, const Command &command, History &log) {
    if (storeContains(store, command.id)) {
        return "ERR DUP_ID";
    }
    Expense expense = makeExpense(command);
    recordAdd(log, expense);
    storeAdd(store, expense);
    return "OK ADD " + std::to_string(command.id);
}

std::string updateExpense(Store &store, const Command &command, History &log) {
    Expense *current = storeFind(store, command.id);
    if (current == nullptr) {
        return "ERR NOT_FOUND";
    }
    recordUpdate(log, *current);
    Expense replacement = makeExpense(command);
    storeReplace(store, replacement);
    return "OK UPDATE " + std::to_string(command.id);
}

std::string deleteExpense(Store &store, const Command &command, History &log) {
    Expense *current = storeFind(store, command.id);
    if (current == nullptr) {
        return "ERR NOT_FOUND";
    }
    recordDelete(log, *current);
    storeRemove(store, command.id);
    return "OK DELETE " + std::to_string(command.id);
}

std::string setBudgetCommand(Store &store, const Command &command, History &log) {
    long long oldLimit = storeGetBudget(store, command.category);
    bool hadBudget = storeHasBudget(store, command.category);
    recordBudget(log, command.category, oldLimit, hadBudget);
    storeSetBudget(store, command.category, command.limit);
    return "OK BUDGET " + command.category + " " +
           std::to_string(command.limit);
}

}  // namespace ep
