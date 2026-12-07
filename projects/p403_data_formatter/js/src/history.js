"use strict";

class History {
  constructor() {
    this.snapshots = [];
  }

  record(store) {
    this.snapshots.push(store.snapshot());
  }

  canUndo() {
    return this.snapshots.length > 0;
  }

  undo(store) {
    if (!this.canUndo()) {
      return false;
    }
    const snapshot = this.snapshots.pop();
    store.restore(snapshot);
    return true;
  }

  discard() {
    if (this.snapshots.length > 0) {
      this.snapshots.pop();
    }
  }

  depth() {
    return this.snapshots.length;
  }

  clear() {
    this.snapshots = [];
  }
}

module.exports = { History };
