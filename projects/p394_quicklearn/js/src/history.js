"use strict";

const HISTORY_LIMIT = 32;

class History {
  constructor() {
    this.snapshots = [];
  }

  push(cards) {
    const copy = cards.map((card) => card.copy());
    this.snapshots.push(copy);
    if (this.snapshots.length > HISTORY_LIMIT) {
      this.snapshots.shift();
    }
  }

  pop() {
    if (this.snapshots.length === 0) {
      return null;
    }
    return this.snapshots.pop();
  }

  depth() {
    return this.snapshots.length;
  }

  clear() {
    this.snapshots = [];
  }
}

module.exports = { History, HISTORY_LIMIT };
