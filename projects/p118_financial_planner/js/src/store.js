"use strict";
const MAX_TXNS = 512;
const MAX_BUDGETS = 64;

class Store {
  constructor() {
    this.txns = [];
    this.budgets = [];
  }

  findTxn(id) {
    for (const txn of this.txns) {
      if (txn.id === id) {
        return txn;
      }
    }
    return undefined;
  }

  findBudget(category) {
    for (const budget of this.budgets) {
      if (budget.cat === category) {
        return budget;
      }
    }
    return undefined;
  }

  addTxn(id, kind, category, amount, day) {
    this.txns.push({ id, kind, cat: category, amount, day });
  }

  addBudget(category, limit) {
    this.budgets.push({ cat: category, limit });
  }
}

module.exports = { Store, MAX_TXNS, MAX_BUDGETS };
