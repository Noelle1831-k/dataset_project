"use strict";

// Entity containers, indexing and aggregate state for the analyzer.

class Store {
  constructor() {
    this.items = new Map();
    this.budgets = new Map();
    this.history = [];
  }

  count() {
    return this.items.size;
  }

  has(eid) {
    return this.items.has(eid);
  }

  get(eid) {
    return this.items.get(eid);
  }

  put(eid, cat, amount, date) {
    this.items.set(eid, { cat, amount, date });
  }

  remove(eid) {
    this.items.delete(eid);
  }

  total() {
    let accumulated = 0;
    for (const record of this.items.values()) {
      accumulated += record.amount;
    }
    return accumulated;
  }

  categoryNames() {
    const names = new Set();
    for (const record of this.items.values()) {
      names.add(record.cat);
    }
    for (const cat of this.budgets.keys()) {
      names.add(cat);
    }
    return Array.from(names).sort();
  }

  setBudget(cat, limit) {
    this.budgets.set(cat, limit);
  }

  hasBudget(cat) {
    return this.budgets.has(cat);
  }

  budgetOf(cat) {
    if (this.budgets.has(cat)) {
      return this.budgets.get(cat);
    }
    return 0;
  }

  dropBudget(cat) {
    this.budgets.delete(cat);
  }
}

module.exports = { Store };
