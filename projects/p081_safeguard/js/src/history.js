"use strict";

const store = require("./store");

const HISTORY_LIMIT = 64;

class History {
  constructor() {
    this.snapshots = [];
  }

  depth() {
    return this.snapshots.length;
  }

  hasUndo() {
    return this.snapshots.length > 0;
  }

  dropOldest() {
    if (this.snapshots.length > 0) {
      this.snapshots.shift();
    }
  }

  push(saved) {
    if (this.snapshots.length >= HISTORY_LIMIT) {
      this.dropOldest();
    }
    this.snapshots.push(saved);
    return this.snapshots.length;
  }

  undo(state) {
    if (!this.hasUndo()) {
      return null;
    }
    const saved = this.snapshots.pop();
    store.restore(state, saved);
    return this.snapshots.length;
  }
}

module.exports = { History, HISTORY_LIMIT };
