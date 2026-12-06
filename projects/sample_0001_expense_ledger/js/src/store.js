"use strict";

class LedgerStore {
  constructor() {
    this.nextId = 1;
    this.expenses = [];
    this.budgets = {};
    this.catTotals = {};
    this.undoStack = [];
    this.totalCents = 0;
    this.activeCount = 0;
  }

  getExpense(eid) {
    if (eid < 1 || eid > this.expenses.length) {
      return undefined;
    }
    return this.expenses[eid - 1];
  }

  applyDelta(cat, delta, countDelta) {
    if (this.catTotals[cat] === undefined) {
      this.catTotals[cat] = 0;
    }
    this.catTotals[cat] += delta;
    this.totalCents += delta;
    this.activeCount += countDelta;
  }
}

module.exports = { LedgerStore };
