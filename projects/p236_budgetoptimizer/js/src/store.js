"use strict";

class Entry {
  constructor(ident, kind, cat, cents) {
    this.id = ident;
    this.kind = kind;
    this.cat = cat;
    this.cents = cents;
  }

  signed() {
    return this.kind === "OUT" ? -this.cents : this.cents;
  }
}

class LedgerAction {
  constructor(op, payload) {
    this.op = op;
    this.payload = payload;
  }
}

class Store {
  constructor() {
    this.entries = new Map();
    this.goals = new Map();
    this.ledger = [];
  }

  add(entry) {
    this.entries.set(entry.id, entry);
  }

  get(ident) {
    return this.entries.get(ident);
  }

  remove(ident) {
    const old = this.entries.get(ident);
    this.entries.delete(ident);
    return old;
  }

  expenses() {
    const pool = [];
    for (const entry of this.entries.values()) {
      if (entry.kind === "OUT") {
        pool.push(entry);
      }
    }
    return pool;
  }

  incomes() {
    const pool = [];
    for (const entry of this.entries.values()) {
      if (entry.kind === "IN") {
        pool.push(entry);
      }
    }
    return pool;
  }

  push(op, payload) {
    this.ledger.push(new LedgerAction(op, payload));
  }

  pop() {
    if (this.ledger.length === 0) {
      return undefined;
    }
    return this.ledger.pop();
  }

  expenseTotal() {
    let total = 0;
    for (const entry of this.expenses()) {
      total += entry.cents;
    }
    return total;
  }

  incomeTotal() {
    let total = 0;
    for (const entry of this.incomes()) {
      total += entry.cents;
    }
    return total;
  }
}

module.exports = { Entry, LedgerAction, Store };
