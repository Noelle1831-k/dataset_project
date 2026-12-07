"use strict";

class History {
  constructor(limit) {
    this.limit = limit === undefined ? 1000 : limit;
    this.snapshots = [];
    this.actions = [];
  }

  depth() {
    return this.snapshots.length;
  }

  record(store, action) {
    if (this.limit <= 0) {
      return;
    }
    while (this.snapshots.length >= this.limit) {
      this.snapshots.shift();
      this.actions.shift();
    }
    this.snapshots.push(store.clone());
    this.actions.push(action);
  }

  discard() {
    if (this.snapshots.length === 0) {
      return null;
    }
    this.snapshots.pop();
    return this.actions.pop();
  }

  undo(store) {
    if (this.snapshots.length === 0) {
      return null;
    }
    const snapshot = this.snapshots.pop();
    const action = this.actions.pop();
    store.restore(snapshot);
    return action;
  }
}

function describeDepth(history) {
  const depth = history.depth();
  if (depth === 0) {
    return "EMPTY";
  }
  return "DEPTH " + depth;
}

module.exports = { History, describeDepth };
