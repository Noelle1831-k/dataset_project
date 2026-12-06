"use strict";

// Snapshot undo stack with bounded depth and human readable labels.

const MAX_HISTORY = 100;

class History {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_HISTORY : limit;
    this.items = [];
  }

  record(store, label) {
    this.items.push({ snapshot: store.clone(), label: label });
    this.trim();
  }

  trim() {
    let removed = 0;
    while (this.items.length > this.limit) {
      this.items.shift();
      removed += 1;
    }
    return removed;
  }

  undo(store) {
    if (this.items.length === 0) {
      return null;
    }
    const entry = this.items.pop();
    store.restore(entry.snapshot);
    return entry.label;
  }

  depth() {
    return this.items.length;
  }

  lastLabel() {
    if (this.items.length === 0) {
      return "NONE";
    }
    return this.items[this.items.length - 1].label;
  }
}

module.exports = { MAX_HISTORY, History };
