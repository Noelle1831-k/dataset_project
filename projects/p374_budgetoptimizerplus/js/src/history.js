"use strict";

class History {
  constructor() {
    this.records = [];
  }

  push(record) {
    this.records.push(record);
  }

  empty() {
    return this.records.length === 0;
  }

  pop() {
    if (this.empty()) {
      return null;
    }
    return this.records.pop();
  }
}

function undoLabel(record) {
  if (record.kind === "BUDGET") {
    return "BUDGET 0";
  }
  return record.kind + " " + record.id;
}

function applyUndo(record, state) {
  const kind = record.kind;
  if (kind === "ADD") {
    state.dropExpense(record.id);
  } else if (kind === "UPD") {
    const expense = state.getExpense(record.id);
    if (expense !== undefined) {
      expense.amount = record.amount;
      expense.day = record.day;
    }
  } else if (kind === "DEL") {
    state.addExpense(record.expense);
  } else if (kind === "BUDGET") {
    if (record.prev === undefined) {
      state.budgets.delete(record.category);
    } else {
      state.budgets.set(record.category, record.prev);
    }
  } else if (kind === "GOAL") {
    state.dropGoal(record.id);
  } else if (kind === "SAVE") {
    const goal = state.getGoal(record.id);
    if (goal !== undefined && goal.saved >= record.amount) {
      goal.saved -= record.amount;
    }
  }
  return undoLabel(record);
}

module.exports = { History, applyUndo, undoLabel };
