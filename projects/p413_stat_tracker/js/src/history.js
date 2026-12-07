"use strict";

const MAX_HISTORY = 2000;

class History {
  constructor() {
    this.snapshots = [];
  }

  clear() {
    this.snapshots = [];
  }

  record(snapshot) {
    this.snapshots.push(snapshot);
    const excess = this.snapshots.length - MAX_HISTORY;
    if (excess > 0) {
      this.snapshots.splice(0, excess);
    }
  }

  depth() {
    return this.snapshots.length;
  }

  undo() {
    if (this.snapshots.length === 0) {
      return null;
    }
    return this.snapshots.pop();
  }
}

module.exports = { History, MAX_HISTORY };
