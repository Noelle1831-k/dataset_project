"use strict";

const MAX_HISTORY = 10000;

class HistoryEntry {
  constructor(action, expense, category, oldLimit, hadBudget) {
    this.action = action;
    this.expense = expense ? expense.copy() : null;
    this.category = category || "";
    this.oldLimit = oldLimit === undefined ? -1 : oldLimit;
    this.hadBudget = Boolean(hadBudget);
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  push(entry) {
    if (this.entries.length < MAX_HISTORY) {
      this.entries.push(entry);
    }
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  empty() {
    return this.entries.length === 0;
  }
}

function recordAdd(log, expense) {
  log.push(new HistoryEntry("ADD", expense, "", -1, false));
}

function recordUpdate(log, expense) {
  log.push(new HistoryEntry("UPDATE", expense, "", -1, false));
}

function recordDelete(log, expense) {
  log.push(new HistoryEntry("DELETE", expense, "", -1, false));
}

function recordBudget(log, category, oldLimit, hadBudget) {
  log.push(new HistoryEntry("BUDGET", null, category, oldLimit, hadBudget));
}

function undo(store, log) {
  const entry = log.pop();
  if (entry === null) {
    return null;
  }
  if (entry.action === "ADD") {
    store.remove(entry.expense.id);
    return ["ADD", String(entry.expense.id)];
  }
  if (entry.action === "UPDATE") {
    store.replace(entry.expense);
    return ["UPDATE", String(entry.expense.id)];
  }
  if (entry.action === "DELETE") {
    store.add(entry.expense.copy());
    return ["DELETE", String(entry.expense.id)];
  }
  if (entry.hadBudget) {
    store.setBudget(entry.category, entry.oldLimit);
  } else {
    store.removeBudget(entry.category);
  }
  return ["BUDGET", entry.category];
}

module.exports = { History, HistoryEntry, recordAdd, recordUpdate,
  recordDelete, recordBudget, undo };
