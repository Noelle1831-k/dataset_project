"use strict";

const { cloneStore } = require("./store");

const HISTORY_LIMIT = 200;

class History {
  constructor() {
    this.entries = [];
  }

  record(store, operation) {
    const snapshot = cloneStore(store);
    this.entries.push({ operation: operation, snapshot: snapshot });
    while (this.entries.length > HISTORY_LIMIT) {
      this.entries.shift();
    }
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries.pop();
    store.series = entry.snapshot.series;
    return entry.operation;
  }

  depth() {
    return this.entries.length;
  }
}

module.exports = { HISTORY_LIMIT, History };
