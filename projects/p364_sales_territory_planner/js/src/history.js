"use strict";

const MAX_HISTORY = 4096;

class Entry {
  constructor(kind, ident, snapshot, oldRep, oldQuota, oldRevenue, oldCustomers) {
    this.kind = kind;
    this.id = ident;
    this.snapshot = snapshot === undefined ? null : snapshot;
    this.oldRep = oldRep === undefined ? null : oldRep;
    this.oldQuota = oldQuota === undefined ? null : oldQuota;
    this.oldRevenue = oldRevenue === undefined ? null : oldRevenue;
    this.oldCustomers = oldCustomers === undefined ? null : oldCustomers;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(entry) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    this.entries.push(entry);
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { MAX_HISTORY, Entry, History };
