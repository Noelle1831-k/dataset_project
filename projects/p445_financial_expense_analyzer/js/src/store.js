"use strict";
// Core ledger containers: expense records and category budgets.

class Expense {
  constructor(eid, cat, amount, day) {
    this.eid = eid;
    this.cat = cat;
    this.amount = amount;
    this.day = day;
  }

  clone() {
    return new Expense(this.eid, this.cat, this.amount, this.day);
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.budgets = new Map();
    this.categories = new Map();
  }

  has(eid) {
    return this.items.has(eid);
  }

  get(eid) {
    const exp = this.items.get(eid);
    return exp === undefined ? null : exp;
  }

  put(exp) {
    this.items.set(exp.eid, exp);
    this.categories.set(exp.cat, true);
  }

  drop(eid) {
    const exp = this.items.get(eid);
    if (exp === undefined) {
      return null;
    }
    this.items.delete(eid);
    this.refreshCategory(exp.cat);
    return exp;
  }

  refreshCategory(cat) {
    for (const exp of this.items.values()) {
      if (exp.cat === cat) {
        return;
      }
    }
    this.categories.delete(cat);
  }

  allItems() {
    return Array.from(this.items.values());
  }

  count() {
    return this.items.size;
  }

  setBudget(cat, limit) {
    const previous = this.budgets.has(cat) ? this.budgets.get(cat) : null;
    this.budgets.set(cat, limit);
    return previous;
  }

  getBudget(cat) {
    return this.budgets.has(cat) ? this.budgets.get(cat) : null;
  }

  dropBudget(cat) {
    this.budgets.delete(cat);
  }

  knownCategories() {
    const keys = new Map();
    for (const cat of this.categories.keys()) {
      keys.set(cat, true);
    }
    for (const cat of this.budgets.keys()) {
      keys.set(cat, true);
    }
    const list = Array.from(keys.keys());
    list.sort();
    return list;
  }

  categoryTotal(cat) {
    let total = 0;
    let seen = 0;
    for (const exp of this.items.values()) {
      if (exp.cat === cat) {
        total += exp.amount;
        seen += 1;
      }
    }
    return [total, seen];
  }
}

module.exports = { Expense, Store };
