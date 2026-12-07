"use strict";

const HISTORY_LIMIT = 64;

class History {
  constructor() {
    this.snapshots = [];
  }

  reset() {
    this.snapshots = [];
  }

  size() {
    return this.snapshots.length;
  }

  record(state) {
    this.snapshots.push(state.clone());
    if (this.snapshots.length > HISTORY_LIMIT) {
      this.snapshots.shift();
    }
  }

  undo(steps) {
    if (steps < 1 || steps > this.snapshots.length) {
      return null;
    }
    let restored = null;
    let count = 0;
    while (count < steps) {
      restored = this.snapshots.pop();
      count += 1;
    }
    return restored;
  }
}

function createHistory() {
  return new History();
}

module.exports = { HISTORY_LIMIT, History, createHistory };
