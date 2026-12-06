#include "app.hpp"

using namespace std;

string undoLabel(const UndoRecord &record) {
    if (record.kind == "BUDGET") {
        return "BUDGET 0";
    }
    return record.kind + " " + to_string(record.id);
}

string applyUndo(const UndoRecord &record, State &state) {
    if (record.kind == "ADD") {
        state.dropExpense(record.id);
    } else if (record.kind == "UPD") {
        Expense *expense = state.getExpense(record.id);
        if (expense != nullptr) {
            expense->amount = record.amount;
            expense->day = record.day;
        }
    } else if (record.kind == "DEL") {
        state.addExpense(record.expense);
    } else if (record.kind == "BUDGET") {
        if (record.hasPrev) {
            state.budgets[record.category] = record.prev;
        } else {
            state.budgets.erase(record.category);
        }
    } else if (record.kind == "GOAL") {
        state.dropGoal(record.id);
    } else if (record.kind == "SAVE") {
        Goal *goal = state.getGoal(record.id);
        if (goal != nullptr && goal->saved >= record.amount) {
            goal->saved -= record.amount;
        }
    }
    return undoLabel(record);
}
