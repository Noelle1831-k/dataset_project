#include "app.hpp"

namespace ep {

void recordAdd(History &log, const Expense &expense) {
    HistoryEntry entry;
    entry.action = "ADD";
    entry.expense = expense;
    entry.hasExpense = true;
    if (static_cast<int>(log.entries.size()) < MAX_HISTORY) {
        log.entries.push_back(entry);
    }
}

void recordUpdate(History &log, const Expense &expense) {
    HistoryEntry entry;
    entry.action = "UPDATE";
    entry.expense = expense;
    entry.hasExpense = true;
    if (static_cast<int>(log.entries.size()) < MAX_HISTORY) {
        log.entries.push_back(entry);
    }
}

void recordDelete(History &log, const Expense &expense) {
    HistoryEntry entry;
    entry.action = "DELETE";
    entry.expense = expense;
    entry.hasExpense = true;
    if (static_cast<int>(log.entries.size()) < MAX_HISTORY) {
        log.entries.push_back(entry);
    }
}

void recordBudget(History &log, const std::string &category,
                  long long oldLimit, bool hadBudget) {
    HistoryEntry entry;
    entry.action = "BUDGET";
    entry.category = category;
    entry.oldLimit = oldLimit;
    entry.hadBudget = hadBudget;
    if (static_cast<int>(log.entries.size()) < MAX_HISTORY) {
        log.entries.push_back(entry);
    }
}

UndoResult undoLast(Store &store, History &log) {
    UndoResult result;
    if (log.entries.empty()) {
        return result;
    }
    HistoryEntry entry = log.entries.back();
    log.entries.pop_back();
    result.available = true;
    result.action = entry.action;
    if (entry.action == "ADD") {
        storeRemove(store, entry.expense.id);
        result.target = std::to_string(entry.expense.id);
    } else if (entry.action == "UPDATE") {
        storeReplace(store, entry.expense);
        result.target = std::to_string(entry.expense.id);
    } else if (entry.action == "DELETE") {
        storeAdd(store, entry.expense);
        result.target = std::to_string(entry.expense.id);
    } else {
        if (entry.hadBudget) {
            storeSetBudget(store, entry.category, entry.oldLimit);
        } else {
            storeRemoveBudget(store, entry.category);
        }
        result.target = entry.category;
    }
    return result;
}

}  // namespace ep
