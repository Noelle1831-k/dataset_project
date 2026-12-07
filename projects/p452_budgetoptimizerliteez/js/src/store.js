"use strict";

const MAX_ITEMS = 1024;
const MAX_GOALS = 64;
const MAX_HISTORY = 1000;

function makeEntry(eid, kind, cat, cents, day) {
  return { eid: eid, kind: kind, cat: cat, cents: cents, day: day };
}

function copyEntry(entry) {
  return makeEntry(entry.eid, entry.kind, entry.cat, entry.cents, entry.day);
}

class Store {
  constructor() {
    this.items = [];
    this.goals = new Map();
    this.hist = [];
    this.index = new Map();
  }

  find(eid) {
    const pos = this.index.get(eid);
    if (pos === undefined) {
      return null;
    }
    return this.items[pos];
  }

  add(entry) {
    if (this.items.length >= MAX_ITEMS) {
      return false;
    }
    this.index.set(entry.eid, this.items.length);
    this.items.push(entry);
    return true;
  }

  remove(eid) {
    const pos = this.index.get(eid);
    if (pos === undefined) {
      return null;
    }
    const removed = this.items.splice(pos, 1)[0];
    this.index.delete(eid);
    for (let i = pos; i < this.items.length; i += 1) {
      this.index.set(this.items[i].eid, i);
    }
    return removed;
  }

  goalLimit(cat) {
    if (!this.goals.has(cat)) {
      return null;
    }
    return this.goals.get(cat);
  }

  setGoal(cat, limit) {
    if (!this.goals.has(cat) && this.goals.size >= MAX_GOALS) {
      return false;
    }
    this.goals.set(cat, limit);
    return true;
  }

  removeGoal(cat) {
    this.goals.delete(cat);
  }

  expenseAmounts() {
    const amounts = [];
    for (const entry of this.items) {
      if (entry.kind === "E") {
        amounts.push(entry.cents);
      }
    }
    return amounts;
  }

  spendingByCategory() {
    const totals = new Map();
    for (const entry of this.items) {
      if (entry.kind !== "E") {
        continue;
      }
      const current = totals.has(entry.cat) ? totals.get(entry.cat) : 0;
      totals.set(entry.cat, current + entry.cents);
    }
    return totals;
  }
}

module.exports = { MAX_ITEMS, MAX_GOALS, MAX_HISTORY, makeEntry, copyEntry, Store };
