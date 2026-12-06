"use strict";

const { recordAction } = require("./history");

function setCategoryBudget(store, cat, cents) {
  store.budgets[cat] = cents;
  return [`OK BUDGET ${cat} ${cents}`];
}

function addExpenseEntry(store, cat, cents, label) {
  const id = store.nextId;
  store.nextId += 1;
  const item = { id: id, category: cat, cents: cents, label: label, active: true };
  store.expenses.push(item);
  store.applyDelta(cat, cents, 1);
  recordAction(store, "ADD", id);
  const lines = [`OK ADD ${id}`];
  const limit = store.budgets[cat];
  if (limit !== undefined && store.catTotals[cat] > limit) {
    lines.push(`ALERT OVER_BUDGET ${cat} ${store.catTotals[cat]}/${limit}`);
  }
  return lines;
}

function deleteExpenseEntry(store, eid) {
  const exp = store.getExpense(eid);
  if (exp === undefined || !exp.active) {
    return ["ERR NOT_FOUND"];
  }
  exp.active = false;
  store.applyDelta(exp.category, -exp.cents, -1);
  recordAction(store, "DEL", eid);
  return [`OK DEL ${eid}`];
}

module.exports = { setCategoryBudget, addExpenseEntry, deleteExpenseEntry };
