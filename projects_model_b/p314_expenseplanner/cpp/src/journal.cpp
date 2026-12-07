#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::recordBudget(const string& period, bool hadValue, i64 previous) {
    JournalEntry entry;
    entry.kind = "BUDGET";
    entry.period = period;
    entry.hadValue = hadValue;
    entry.previous = previous;
    entries_.push_back(entry);
}

void Journal::recordAdd(const Expense& expense) {
    JournalEntry entry;
    entry.kind = "ADD";
    entry.expense = expense;
    entries_.push_back(entry);
}

void Journal::recordUpdate(const Expense& oldExpense) {
    JournalEntry entry;
    entry.kind = "UPDATE";
    entry.expense = oldExpense;
    entries_.push_back(entry);
}

void Journal::recordRemove(const Expense& oldExpense) {
    JournalEntry entry;
    entry.kind = "REMOVE";
    entry.expense = oldExpense;
    entries_.push_back(entry);
}

RollbackResult Journal::rollback(Registry& registry, i64 steps) {
    RollbackResult result;
    while (!entries_.empty() && result.actual < steps) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        string key;
        if (entry.kind == "BUDGET") {
            if (entry.hadValue) {
                registry.setBudget(entry.period, entry.previous);
            } else {
                registry.clearBudget(entry.period);
            }
            key = entry.period;
        } else if (entry.kind == "ADD") {
            registry.drop(entry.expense.ident);
            key = to_string(entry.expense.ident);
        } else {
            registry.put(entry.expense);
            key = to_string(entry.expense.ident);
        }
        result.lines.push_back("UNDO " + entry.kind + " " + key);
        ++result.actual;
    }
    result.lines.push_back("OK ROLLBACK " + to_string(result.actual));
    return result;
}

size_t Journal::depth() const {
    return entries_.size();
}
