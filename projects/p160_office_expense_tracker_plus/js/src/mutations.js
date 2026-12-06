"use strict";

const { MAX_EXPENSES, MAX_BUDGETS } = require("./store");

function addExpense(store, history, expenseId, category, amount, day) {
  if (store.has(expenseId)) {
    return "DUP";
  }
  if (store.count() >= MAX_EXPENSES) {
    return "FULL";
  }
  const expense = { id: expenseId, cat: category, amount, day };
  store.insert(expense);
  history.push({ kind: "ADD", id: expenseId });
  return null;
}

function updateExpense(store, history, expenseId, amount, category) {
  const expense = store.get(expenseId);
  if (expense === undefined) {
    return "MISSING";
  }
  const previous = { ...expense };
  expense.amount = amount;
  expense.cat = category;
  history.push({ kind: "UPD", prev: previous });
  return null;
}

function deleteExpense(store, history, expenseId) {
  const expense = store.get(expenseId);
  if (expense === undefined) {
    return "MISSING";
  }
  const previous = { ...expense };
  store.remove(expenseId);
  history.push({ kind: "DEL", prev: previous });
  return null;
}

function setBudget(store, history, category, limit) {
  if (!store.hasBudget(category) && store.budgets.size >= MAX_BUDGETS) {
    return "FULL";
  }
  const previous = store.hasBudget(category) ? store.budgetOf(category) : null;
  store.setBudget(category, limit);
  history.push({ kind: "BUDGET", cat: category, prevLimit: previous });
  return null;
}

function undo(store, history) {
  const record = history.peek();
  if (record === null) {
    return null;
  }
  history.pop();
  const kind = record.kind;
  if (kind === "ADD") {
    store.remove(record.id);
  } else if (kind === "UPD") {
    store.insert(record.prev);
  } else if (kind === "DEL") {
    store.insert(record.prev);
  } else if (kind === "BUDGET") {
    if (record.prevLimit === null) {
      store.dropBudget(record.cat);
    } else {
      store.setBudget(record.cat, record.prevLimit);
    }
  }
  return kind;
}

module.exports = { addExpense, updateExpense, deleteExpense, setBudget, undo };
