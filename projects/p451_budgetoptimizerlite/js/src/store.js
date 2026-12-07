"use strict";

const parser = require("./parser");

class Entry {
  constructor(eid, kind, amount, cat, goal, prio) {
    this.eid = eid;
    this.kind = kind;
    this.amount = amount;
    this.cat = cat;
    this.goal = goal;
    this.prio = prio;
  }

  clone() {
    return new Entry(this.eid, this.kind, this.amount, this.cat, this.goal, this.prio);
  }

  balance() {
    if (this.kind === "expense") {
      return this.amount - this.goal;
    }
    return this.amount;
  }
}

class Store {
  constructor() {
    this.entries = {};
    this.history = [];
    this.seq = 0;
  }

  count() {
    return Object.keys(this.entries).length;
  }

  find(eid) {
    if (Object.prototype.hasOwnProperty.call(this.entries, eid)) {
      return this.entries[eid];
    }
    return undefined;
  }

  has(eid) {
    return Object.prototype.hasOwnProperty.call(this.entries, eid);
  }

  insert(entry) {
    this.entries[entry.eid] = entry;
    this.seq += 1;
  }

  remove(eid) {
    const old = this.find(eid);
    if (old === undefined) {
      return null;
    }
    delete this.entries[eid];
    this.seq += 1;
    return old;
  }

  idsSorted() {
    return Object.keys(this.entries).sort();
  }

  byCategory(cat) {
    const out = [];
    for (const eid of this.idsSorted()) {
      const e = this.entries[eid];
      if (e.cat === cat) {
        out.push(e);
      }
    }
    return out;
  }

  expenses() {
    const out = [];
    for (const eid of this.idsSorted()) {
      if (this.entries[eid].kind === "expense") {
        out.push(this.entries[eid]);
      }
    }
    return out;
  }

  incomes() {
    const out = [];
    for (const eid of this.idsSorted()) {
      if (this.entries[eid].kind === "income") {
        out.push(this.entries[eid]);
      }
    }
    return out;
  }

  pushHistory(record) {
    this.history.push(record);
    while (this.history.length > parser.MAX_HISTORY) {
      this.history.shift();
    }
  }

  popHistory() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }
}

module.exports = { Entry, Store };
