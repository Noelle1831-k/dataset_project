"use strict";

const DEFAULT_LIMIT = 100;

class History {
  constructor(limit = DEFAULT_LIMIT) {
    this.stack = [];
    this.limit = limit;
  }

  record(snapshot) {
    this.stack.push(snapshot);
    if (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  depth() {
    return this.stack.length;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return -1;
    }
    const snapshot = this.stack.pop();
    store.restore(snapshot);
    return this.stack.length;
  }

  clear() {
    this.stack = [];
  }
}

function undo(store, history) {
  const depth = history.undo(store);
  if (depth < 0) {
    return ["ERR EMPTY"];
  }
  return [`OK UNDO ${depth}`];
}

module.exports = { History, undo, DEFAULT_LIMIT };
