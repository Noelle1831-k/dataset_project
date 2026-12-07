"use strict";

function createJournal() {
  const entries = [];
  let rollbacks = 0;

  function recordBudget(period, hadValue, previous) {
    entries.push({ kind: "BUDGET", payload: period, hadValue, previous });
  }

  function recordAdd(expense) {
    entries.push({ kind: "ADD", payload: expense, hadValue: false, previous: null });
  }

  function recordUpdate(oldExpense) {
    entries.push({ kind: "UPDATE", payload: oldExpense, hadValue: false, previous: null });
  }

  function recordRemove(oldExpense) {
    entries.push({ kind: "REMOVE", payload: oldExpense, hadValue: false, previous: null });
  }

  function rollback(registry, steps) {
    const lines = [];
    let actual = 0;
    while (entries.length > 0 && actual < steps) {
      const entry = entries.pop();
      let key;
      if (entry.kind === "BUDGET") {
        if (entry.hadValue) {
          registry.setBudget(entry.payload, entry.previous);
        } else {
          registry.clearBudget(entry.payload);
        }
        key = entry.payload;
      } else if (entry.kind === "ADD") {
        registry.drop(entry.payload.ident);
        key = entry.payload.ident;
      } else {
        registry.put(entry.payload);
        key = entry.payload.ident;
      }
      lines.push(`UNDO ${entry.kind} ${key}`);
      actual += 1;
    }
    rollbacks += 1;
    lines.push(`OK ROLLBACK ${actual}`);
    return { lines, actual };
  }

  function depth() {
    return entries.length;
  }

  return { recordBudget, recordAdd, recordUpdate, recordRemove, rollback, depth, rollbacks };
}

module.exports = { createJournal };
